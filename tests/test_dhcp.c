/** Docstring: test_dhcp.c -- host proof of the DHCP message code against
 * good, damaged and hostile replies (make test-dhcp). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dhcp_msg.h"

#define XID 0x12345678u
#define FUZZ_ROUNDS 200000
#define REPLY_MAX 400

static int failures;
#define CHECK(c, m) do { if (!(c)) { printf("FAIL %s\n", m); failures++; } } while (0)

static const unsigned char mac[6] = { 0x52, 0x54, 0, 1, 2, 3 };

/** Docstring: Start a reply; options follow at DHCP_FIXED_LEN. */
static unsigned reply(unsigned char *p, const unsigned char *options, unsigned n) {
    unsigned char ask[DHCP_REQUEST_LEN];
    dhcp_build(ask, DHCP_DISCOVER, XID, mac, 0, 0);
    memcpy(p, ask, DHCP_FIXED_LEN);
    p[0] = 2;
    memcpy(p + 16, (unsigned char[]){ 192, 168, 7, 40 }, 4);
    memcpy(p + DHCP_FIXED_LEN, options, n);
    return DHCP_FIXED_LEN + n;
}

/** Docstring: Parse in a block of exactly n bytes, so the address checker
 * sees any read past the end. */
static int parse(const unsigned char *p, unsigned n, dhcp_reply_t *r) {
    unsigned char *tight = malloc(n ? n : 1);
    int ok;
    memcpy(tight, p, n);
    ok = dhcp_parse(tight, n, XID, mac, r);
    free(tight);
    return ok;
}

int main(void) {
    static const unsigned char good[] = { 53, 1, DHCP_ACK, 0, 1, 4, 255, 255, 0, 0, 3, 8, 192, 168, 7, 1, 192, 168, 7, 2,
                                          6, 4, 9, 9, 9, 9, 51, 4, 0, 0, 14, 16, 54, 4, 192, 168, 7, 1, 255 };
    unsigned char p[REPLY_MAX], ask[DHCP_REQUEST_LEN];
    dhcp_reply_t r;
    unsigned n, i, k;
    dhcp_build(ask, DHCP_REQUEST, XID, mac, (unsigned char[]){ 1, 2, 3, 4 }, (unsigned char[]){ 5, 6, 7, 8 });
    CHECK(ask[0] == 1 && dhcp_get32(ask + 4) == XID && !memcmp(ask + 28, mac, 6), "a request names the machine");
    CHECK(!memcmp(ask + 240, "\x35\x01\x03\x32\x04\x01\x02\x03\x04\x36\x04\x05\x06\x07\x08", 15), "a request's options");
    n = reply(p, good, sizeof(good));
    CHECK(parse(p, n, &r) && r.type == DHCP_ACK && r.ip[3] == 40 && r.mask[1] == 255 && r.mask[2] == 0 &&
          r.router[3] == 1 && r.dns[0] == 9 && r.lease_s == 3600 && r.server[3] == 1, "a good reply is read");
    CHECK(!dhcp_parse(p, n, XID + 1, mac, &r), "another transaction");
    CHECK(!dhcp_parse(p, n, XID, (unsigned char[]){ 1, 2, 3, 4, 5, 6 }, &r), "another machine");
    p[0] = 1; CHECK(!parse(p, n, &r), "a request is not a reply"); p[0] = 2;
    p[236] ^= 1; CHECK(!parse(p, n, &r), "no magic cookie"); p[236] ^= 1;
    for (i = 0; i < DHCP_FIXED_LEN; i++) CHECK(!parse(p, i, &r), "a short message");
    for (i = DHCP_FIXED_LEN; i < n; i++) (void)parse(p, i, &r);
    p[16] = 0; CHECK(!parse(p, n, &r), "address 0"); p[16] = 127; CHECK(!parse(p, n, &r), "loopback address");
    p[16] = 239; CHECK(!parse(p, n, &r), "multicast address"); p[16] = 255; CHECK(!parse(p, n, &r), "broadcast address");
    n = reply(p, (unsigned char[]){ 53, 1, DHCP_OFFER, 1, 4, 255, 0, 255, 0, 3, 4, 10, 0, 0, 1, 51, 4, 0, 0, 0, 0, 255 }, 22);
    CHECK(parse(p, n, &r) && r.mask[1] == 255 && r.mask[2] == 255 && r.mask[3] == 0, "an impossible mask");
    CHECK(r.router[0] == 0 && r.dns[0] == 0, "an unreachable router is dropped");
    CHECK(r.lease_s == DHCP_LEASE_MIN_S, "a zero lease does not renew without pause");
    n = reply(p, (unsigned char[]){ 53, 1, DHCP_ACK, 3, 200, 1 }, 6);
    CHECK(!parse(p, n, &r), "an option past the end");
    n = reply(p, (unsigned char[]){ 53, 1, DHCP_ACK, 3 }, 4);
    CHECK(!parse(p, n, &r), "an option without its length");
    n = reply(p, (unsigned char[]){ 53, 1, DHCP_ACK, 3, 2, 1, 1, 255 }, 8);
    CHECK(parse(p, n, &r) && r.router[0] == 0, "a short router option");
    n = reply(p, (unsigned char[]){ 53, 1, DHCP_NAK, 255 }, 4);
    CHECK(parse(p, n, &r) && r.type == DHCP_NAK, "a refusal");
    n = reply(p, (unsigned char[]){ 255 }, 1);
    CHECK(!parse(p, n, &r), "no message type");
    srand(1);
    for (k = 0; k < FUZZ_ROUNDS; k++) {
        n = reply(p, good, sizeof(good));
        for (i = 0; i < 4; i++) p[DHCP_FIXED_LEN + (unsigned)rand() % sizeof(good)] = (unsigned char)rand();
        n -= (unsigned)rand() % sizeof(good);
        if (parse(p, n, &r) && r.type != DHCP_NAK)
            if (!dhcp_host_ok(r.ip) || !dhcp_mask_ok(r.mask)) { CHECK(0, "a damaged reply stays usable"); break; }
    }
    printf(failures ? "dhcp: %d failures\n" : "dhcp: ok\n", failures);
    return failures != 0;
}
