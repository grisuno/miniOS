/** Docstring: dhcp_msg.h - DHCP client messages (RFC 2131, RFC 2132).
 *
 * Pure: builds requests and reads replies in caller buffers, no kernel
 * dependency, so tests/test_dhcp.c (make test-dhcp) runs it on the host
 * against hostile replies. Anybody on the network can answer a DHCP request:
 * every length is checked, and an address nobody could use is refused.
 */
#ifndef DHCP_MSG_H
#define DHCP_MSG_H

#define DHCP_CLIENT_PORT 68
#define DHCP_SERVER_PORT 67
#define DHCP_DISCOVER 1
#define DHCP_OFFER    2
#define DHCP_REQUEST  3
#define DHCP_ACK      5
#define DHCP_NAK      6

/** Docstring: Fixed part with the magic cookie, and the size every request is
 * padded to (the least some servers accept). */
#define DHCP_FIXED_LEN 240u
#define DHCP_REQUEST_LEN 300u
/** Docstring: Shortest lease honoured and the one assumed when none is given. */
#define DHCP_LEASE_MIN_S 60u
#define DHCP_LEASE_DEFAULT_S 3600u

#define DHCP_OPT_PAD 0
#define DHCP_OPT_MASK 1
#define DHCP_OPT_ROUTER 3
#define DHCP_OPT_DNS 6
#define DHCP_OPT_WANTED_IP 50
#define DHCP_OPT_LEASE 51
#define DHCP_OPT_TYPE 53
#define DHCP_OPT_SERVER 54
#define DHCP_OPT_LIST 55
#define DHCP_OPT_END 255

/** Docstring: What a reply says. Addresses are network order; all zero means
 * not given. */
typedef struct {
    int           type;
    unsigned char ip[4];
    unsigned char mask[4];
    unsigned char router[4];
    unsigned char dns[4];
    unsigned char server[4];
    unsigned int  lease_s;
} dhcp_reply_t;

static inline unsigned int dhcp_get32(const unsigned char *p) {
    return ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) | ((unsigned int)p[2] << 8) | p[3];
}

static inline void dhcp_put32(unsigned char *p, unsigned int v) {
    p[0] = (unsigned char)(v >> 24);
    p[1] = (unsigned char)(v >> 16);
    p[2] = (unsigned char)(v >> 8);
    p[3] = (unsigned char)v;
}

/** Docstring: 1 for an address one machine can have. */
static inline int dhcp_host_ok(const unsigned char ip[4]) {
    return ip[0] != 0 && ip[0] != 127 && ip[0] < 224;
}

/** Docstring: 1 for a netmask: ones, then zeros, neither missing. */
static inline int dhcp_mask_ok(const unsigned char mask[4]) {
    unsigned int hole = ~dhcp_get32(mask);
    return hole != 0 && hole != 0xFFFFFFFFu && (hole & (hole + 1u)) == 0;
}

static inline int dhcp_same_net(const unsigned char a[4], const unsigned char b[4], const unsigned char mask[4]) {
    return ((dhcp_get32(a) ^ dhcp_get32(b)) & dhcp_get32(mask)) == 0;
}

/** Docstring: Write a DISCOVER or REQUEST of DHCP_REQUEST_LEN bytes. want and
 * server may be null. The reply is asked for by broadcast: this machine has no
 * address yet. */
static inline void dhcp_build(unsigned char out[DHCP_REQUEST_LEN], int type, unsigned int xid,
                              const unsigned char mac[6], const unsigned char *want,
                              const unsigned char *server) {
    static const unsigned char ask[4] = { DHCP_OPT_MASK, DHCP_OPT_ROUTER, DHCP_OPT_DNS, DHCP_OPT_LEASE };
    unsigned i, n = DHCP_FIXED_LEN;
    for (i = 0; i < DHCP_REQUEST_LEN; i++) out[i] = 0;
    out[0] = 1;
    out[1] = 1;
    out[2] = 6;
    dhcp_put32(out + 4, xid);
    out[10] = 0x80;
    for (i = 0; i < 6; i++) out[28 + i] = mac[i];
    dhcp_put32(out + 236, 0x63825363u);
    out[n++] = DHCP_OPT_TYPE;
    out[n++] = 1;
    out[n++] = (unsigned char)type;
    if (want) {
        out[n++] = DHCP_OPT_WANTED_IP;
        out[n++] = 4;
        for (i = 0; i < 4; i++) out[n++] = want[i];
    }
    if (server) {
        out[n++] = DHCP_OPT_SERVER;
        out[n++] = 4;
        for (i = 0; i < 4; i++) out[n++] = server[i];
    }
    out[n++] = DHCP_OPT_LIST;
    out[n++] = sizeof(ask);
    for (i = 0; i < sizeof(ask); i++) out[n++] = ask[i];
    out[n] = DHCP_OPT_END;
}

/** Docstring: Read a reply to transaction xid of machine mac. Returns 0 when
 * it is not one, is damaged, or offers an address no machine can have. A
 * missing or impossible mask becomes 255.255.255.0; a router outside the
 * network is dropped, since it could not be reached. */
static inline int dhcp_parse(const unsigned char *p, unsigned len, unsigned int xid,
                             const unsigned char mac[6], dhcp_reply_t *r) {
    unsigned i, n = DHCP_FIXED_LEN;
    unsigned char *field;
    for (i = 0; i < sizeof(*r); i++) ((unsigned char *)r)[i] = 0;
    if (len < DHCP_FIXED_LEN || p[0] != 2 || p[1] != 1 || p[2] != 6) return 0;
    if (dhcp_get32(p + 4) != xid || dhcp_get32(p + 236) != 0x63825363u) return 0;
    for (i = 0; i < 6; i++) if (p[28 + i] != mac[i]) return 0;
    for (i = 0; i < 4; i++) r->ip[i] = p[16 + i];
    r->lease_s = DHCP_LEASE_DEFAULT_S;
    while (n < len && p[n] != DHCP_OPT_END) {
        unsigned code = p[n++], size;
        if (code == DHCP_OPT_PAD) continue;
        if (n >= len) return 0;
        size = p[n++];
        if (size > len - n) return 0;
        field = code == DHCP_OPT_MASK ? r->mask : code == DHCP_OPT_ROUTER ? r->router
              : code == DHCP_OPT_DNS ? r->dns : code == DHCP_OPT_SERVER ? r->server : 0;
        if (field && size >= 4) for (i = 0; i < 4; i++) field[i] = p[n + i];
        if (code == DHCP_OPT_TYPE && size == 1) r->type = p[n];
        if (code == DHCP_OPT_LEASE && size == 4) r->lease_s = dhcp_get32(p + n);
        n += size;
    }
    if (r->lease_s < DHCP_LEASE_MIN_S) r->lease_s = DHCP_LEASE_MIN_S;
    if (r->type == DHCP_NAK) return 1;
    if (r->type != DHCP_OFFER && r->type != DHCP_ACK) return 0;
    if (!dhcp_host_ok(r->ip)) return 0;
    if (!dhcp_mask_ok(r->mask)) {
        r->mask[0] = r->mask[1] = r->mask[2] = 255;
        r->mask[3] = 0;
    }
    if (!dhcp_host_ok(r->router) || !dhcp_same_net(r->router, r->ip, r->mask))
        for (i = 0; i < 4; i++) r->router[i] = 0;
    if (!dhcp_host_ok(r->dns)) for (i = 0; i < 4; i++) r->dns[i] = 0;
    return 1;
}

#endif
