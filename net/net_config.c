/** Docstring: net_config.c - IPv4 configuration over DHCP. Contract in
 * headers/net/net_config.h and docs/spec/network.md ("Automatic address").
 *
 * A machine without an answer keeps the addresses of QEMU's user network,
 * which is where MiniOS ran before it could ask.
 */
#include "kernel.h"
#include "net.h"
#include "randmix.h"
#include "dhcp_msg.h"
#include "net/net_config.h"

/** Docstring: How long to wait for each answer, how often to ask, how long to
 * leave an unanswered network alone, and the longest wait between renewals. */
#define ANSWER_MS     1000UL
#define TRIES_BOOT    3
#define TRIES_LATER   1
#define RETRY_MS      30000UL
/** Docstring: Longest a card takes to agree a speed after it starts. */
#define CABLE_MS      4000UL
#define RENEW_MAX_S   86400UL

#define ETH_LEN 14u
#define IP_LEN 20u
#define UDP_LEN 8u
#define IP_TTL 64
#define FRAME_LEN (ETH_LEN + IP_LEN + UDP_LEN + DHCP_REQUEST_LEN)

#define RESOLV_PATH "etc/resolv.conf"
#define RESOLV_TMP "etc/resolv.new"
#define RESOLV_MAX 64

net_config_t net_config = { { NET_IP_ADDR }, { NET_NETMASK }, { NET_GATEWAY }, { NET_DNS }, 0 };

static volatile int waiting;
static volatile int answered;
static unsigned int transaction;
static int wanted_type;
static unsigned char wanted_server[4];
static dhcp_reply_t answer;
static unsigned long next_ms;
static unsigned char preferred_dns[4];
static int busy;

static int is_zero(const unsigned char ip[4]) {
    return !(ip[0] | ip[1] | ip[2] | ip[3]);
}

const unsigned char *net_config_dns(void) {
    return is_zero(preferred_dns) ? net_config.dns : preferred_dns;
}

/** Docstring: Tell C library programs which name server is in use. The file is
 * written only when it says something else. */
static void publish_dns(void) {
    const unsigned char *dns = net_config_dns();
    char text[RESOLV_MAX], old[RESOLV_MAX];
    int n;
    ksprintf(text, "nameserver %u.%u.%u.%u\n", dns[0], dns[1], dns[2], dns[3]);
    n = kfile_load_persistent(RESOLV_PATH, old, sizeof(old) - 1);
    if (n < 0) return;
    old[n] = '\0';
    if (kstrcmp(old, text) != 0 &&
        kfile_save_persistent(RESOLV_PATH, RESOLV_TMP, text, (unsigned)kstrlen(text)) != 0)
        kprintf("net: cannot write %s\n", RESOLV_PATH);
}

void net_config_prefer_dns(const unsigned char ip[4]) {
    kmemcpy(preferred_dns, ip, 4);
    publish_dns();
}

int net_config_waiting(void) {
    return waiting;
}

void net_config_rx(const unsigned char *data, unsigned len) {
    dhcp_reply_t r;
    if (!waiting || answered || !dhcp_parse(data, len, transaction, net_link_mac(), &r)) return;
    if (r.type != wanted_type && !(wanted_type == DHCP_ACK && r.type == DHCP_NAK)) return;
    if (wanted_type == DHCP_ACK && kmemcmp(r.server, wanted_server, 4) != 0) return;
    answer = r;
    answered = 1;
}

/** Docstring: Broadcast one request from an address-less machine. */
static int send_request(int type, const unsigned char *want, const unsigned char *server) {
    unsigned char *frame = kmalloc(FRAME_LEN), *ip, *udp;
    const unsigned char *mac = net_link_mac();
    int ok;
    if (!frame) return 0;
    kmemset(frame, 0, FRAME_LEN);
    kmemset(frame, 0xFF, NET_ETH_ALEN);
    kmemcpy(frame + 6, mac, NET_ETH_ALEN);
    frame[12] = NET_ETHERTYPE_IP >> 8;
    ip = frame + ETH_LEN;
    ip[0] = 0x45;
    ip[2] = (unsigned char)((FRAME_LEN - ETH_LEN) >> 8);
    ip[3] = (unsigned char)(FRAME_LEN - ETH_LEN);
    ip[8] = IP_TTL;
    ip[9] = NET_PROTO_UDP;
    kmemset(ip + 16, 0xFF, 4);
    {
        unsigned short sum = net_checksum(ip, IP_LEN);
        ip[10] = (unsigned char)(sum >> 8);
        ip[11] = (unsigned char)sum;
    }
    udp = ip + IP_LEN;
    udp[1] = DHCP_CLIENT_PORT;
    udp[3] = DHCP_SERVER_PORT;
    udp[4] = (unsigned char)((UDP_LEN + DHCP_REQUEST_LEN) >> 8);
    udp[5] = (unsigned char)(UDP_LEN + DHCP_REQUEST_LEN);
    dhcp_build(udp + UDP_LEN, type, transaction, mac, want, server);
    ok = net_link_send(frame, FRAME_LEN);
    kfree(frame);
    return ok;
}

/** Docstring: Send a request and wait for its answer. Returns 1 with it in
 * answer. */
static int exchange(int type, int reply_type, const unsigned char *want, const unsigned char *server) {
    unsigned long deadline;
    wanted_type = reply_type;
    if (server) kmemcpy(wanted_server, server, 4);
    answered = 0;
    waiting = 1;
    if (send_request(type, want, server)) {
        deadline = net_time_ms() + ANSWER_MS;
        while (!answered && (long)(net_time_ms() - deadline) < 0) net_link_poll();
    }
    waiting = 0;
    return answered;
}

/** Docstring: Take over what the server confirmed. */
static void adopt(void) {
    if (kmemcmp(net_config.ip, answer.ip, 4) != 0 || kmemcmp(net_config.router, answer.router, 4) != 0)
        net_link_forget();
    kmemcpy(net_config.ip, answer.ip, 4);
    kmemcpy(net_config.mask, answer.mask, 4);
    kmemcpy(net_config.router, answer.router, 4);
    kmemcpy(net_config.dns, is_zero(answer.dns) ? answer.router : answer.dns, 4);
    net_config.leased = 1;
}

/** Docstring: The whole conversation, tries times at most. */
static int acquire(int tries) {
    const unsigned char *mac = net_link_mac();
    dhcp_reply_t offer;
    unsigned long renew_s;
    if (!mac) return 0;
    if (!net_link_up()) tries = 0;
    while (tries-- > 0) {
        transaction = (unsigned int)randmix64(arch_cycle_counter() ^ ((unsigned long)mac[4] << 8 | mac[5]));
        if (!exchange(DHCP_DISCOVER, DHCP_OFFER, net_config.leased ? net_config.ip : 0, 0)) continue;
        offer = answer;
        if (!exchange(DHCP_REQUEST, DHCP_ACK, offer.ip, offer.server) || answer.type != DHCP_ACK) continue;
        adopt();
        renew_s = answer.lease_s / 2u;
        if (renew_s > RENEW_MAX_S) renew_s = RENEW_MAX_S;
        next_ms = net_time_ms() + renew_s * 1000UL;
        return 1;
    }
    next_ms = net_time_ms() + RETRY_MS;
    return 0;
}

static void report(void) {
    const net_config_t *c = &net_config;
    if (!net_link_up())
        kprintf("net: no cable connected\n");
    else if (!c->leased)
        kprintf("net: no DHCP answer, using %u.%u.%u.%u\n", c->ip[0], c->ip[1], c->ip[2], c->ip[3]);
    else
        kprintf("net: address %u.%u.%u.%u gateway %u.%u.%u.%u from DHCP\n", c->ip[0], c->ip[1], c->ip[2],
                c->ip[3], c->router[0], c->router[1], c->router[2], c->router[3]);
}

void net_config_update(int boot) {
    if (!net_link_mac() || (!boot && (long)(net_time_ms() - next_ms) < 0)) return;
    if (__sync_lock_test_and_set(&busy, 1)) return;
    if (boot) {
        unsigned long end = net_time_ms() + CABLE_MS;
        while (!net_link_up() && net_time_ms() < end) net_link_poll();
    }
    if (acquire(boot ? TRIES_BOOT : TRIES_LATER) || boot) publish_dns();
    __sync_lock_release(&busy);
    if (boot) report();
}

int net_config_renew(void) {
    int ok;
    if (__sync_lock_test_and_set(&busy, 1)) return 0;
    ok = acquire(TRIES_BOOT);
    if (ok) publish_dns();
    __sync_lock_release(&busy);
    report();
    return ok;
}
