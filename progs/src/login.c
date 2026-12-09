/*
 * login - authenticate a user against /etc/passwd, /etc/shadow and
 * /etc/group, then adopt the account identity and exec its shell.
 *
 * Shadow entries use `$pbkdf2-sha256$<rounds>$<salt hex>$<digest hex>`
 * (PBKDF2-HMAC-SHA256, 32-byte key). An unknown user and a bad password
 * answer the same "Login incorrect", never revealing which half failed.
 * On success supplementary groups come from /etc/group (the primary gid
 * is included like initgroups), then setgid, setuid and execve of the
 * passwd shell field. Raw syscalls, no libc, run with mrun.
 */

#include <stdint.h>

#include "minios_abi.h"

struct lg_note {
    uint32_t namesz;
    uint32_t descsz;
    uint32_t type;
    char     name[sizeof MINIOS_NOTE_NAME];
    uint32_t desc;
};

__attribute__((section(".note.minios.process"), used, aligned(4)))
static const struct lg_note lg_process_note = {
    sizeof MINIOS_NOTE_NAME, sizeof(uint32_t), MINIOS_NOTE_PROCESS, MINIOS_NOTE_NAME, 1u
};

static long lg_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6) {
    long ret;
    register long r10 __asm__("r10") = a4;
    register long r8 __asm__("r8") = a5;
    register long r9 __asm__("r9") = a6;
    __asm__ volatile("syscall"
                     : "=a"(ret)
                     : "a"(n), "D"(a1), "S"(a2), "d"(a3),
                       "r"(r10), "r"(r8), "r"(r9)
                     : "rcx", "r11", "memory");
    return ret;
}

#define LG_SYS_login 256
#define LG_SYS_ioctl   16
#define LG_SYS_read     0
#define LG_SYS_write    1
#define LG_SYS_open     2
#define LG_SYS_close    3
#define LG_SYS_execve   59
#define LG_SYS_nanosleep 35
#define LG_SYS_exit     60
#define LG_SYS_geteuid  107
#define LG_SYS_setuid   105
#define LG_SYS_setgid   106
#define LG_SYS_setgroups 116

#define LG_NGROUPS 16

struct lg_sha {
    unsigned h[8];
    unsigned long long len;
    unsigned char buf[64];
    unsigned n;
};

static const unsigned lg_k256[64] = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u,
    0x923f82a4u, 0xab1c5ed5u, 0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u,
    0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u, 0xe49b69c1u, 0xefbe4786u,
    0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
    0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u,
    0x06ca6351u, 0x14292967u, 0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u,
    0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u, 0xa2bfe8a1u, 0xa81a664bu,
    0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
    0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au,
    0x5b9cca4fu, 0x682e6ff3u, 0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u,
    0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u,
};

static unsigned lg_ror(unsigned x, unsigned n) { return (x >> n) | (x << (32 - n)); }

static void lg_sha_block(struct lg_sha *c, const unsigned char *p) {
    unsigned w[64], a, b, cc, d, e, f, g, h, t1, t2, i;
    for (i = 0; i < 16; i++)
        w[i] = ((unsigned)p[4 * i] << 24) | ((unsigned)p[4 * i + 1] << 16) |
               ((unsigned)p[4 * i + 2] << 8) | (unsigned)p[4 * i + 3];
    for (i = 16; i < 64; i++) {
        unsigned s0 = lg_ror(w[i - 15], 7) ^ lg_ror(w[i - 15], 18) ^ (w[i - 15] >> 3);
        unsigned s1 = lg_ror(w[i - 2], 17) ^ lg_ror(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    a = c->h[0]; b = c->h[1]; cc = c->h[2]; d = c->h[3];
    e = c->h[4]; f = c->h[5]; g = c->h[6]; h = c->h[7];
    for (i = 0; i < 64; i++) {
        unsigned s1 = lg_ror(e, 6) ^ lg_ror(e, 11) ^ lg_ror(e, 25);
        unsigned ch = (e & f) ^ (~e & g);
        t1 = h + s1 + ch + lg_k256[i] + w[i];
        t2 = (lg_ror(a, 2) ^ lg_ror(a, 13) ^ lg_ror(a, 22)) + ((a & b) ^ (a & cc) ^ (b & cc));
        h = g; g = f; f = e; e = d + t1;
        d = cc; cc = b; b = a; a = t1 + t2;
    }
    c->h[0] += a; c->h[1] += b; c->h[2] += cc; c->h[3] += d;
    c->h[4] += e; c->h[5] += f; c->h[6] += g; c->h[7] += h;
}

static void lg_sha_init(struct lg_sha *c) {
    c->h[0] = 0x6a09e667u; c->h[1] = 0xbb67ae85u; c->h[2] = 0x3c6ef372u;
    c->h[3] = 0xa54ff53au; c->h[4] = 0x510e527fu; c->h[5] = 0x9b05688cu;
    c->h[6] = 0x1f83d9abu; c->h[7] = 0x5be0cd19u;
    c->len = 0; c->n = 0;
}

static void lg_sha_update(struct lg_sha *c, const void *data, unsigned long len) {
    const unsigned char *p = (const unsigned char *)data;
    c->len += len;
    while (len) {
        unsigned take = 64 - c->n;
        if (take > len) take = (unsigned)len;
        for (unsigned i = 0; i < take; i++) c->buf[c->n + i] = p[i];
        c->n += take; p += take; len -= take;
        if (c->n == 64) { lg_sha_block(c, c->buf); c->n = 0; }
    }
}

static void lg_sha_final(struct lg_sha *c, unsigned char out[32]) {
    unsigned long long bits = c->len * 8;
    unsigned char pad = 0x80;
    unsigned char zero = 0;
    lg_sha_update(c, &pad, 1);
    while (c->n != 56) lg_sha_update(c, &zero, 1);
    for (int i = 7; i >= 0; i--) {
        unsigned char b = (unsigned char)(bits >> (8 * i));
        lg_sha_update(c, &b, 1);
    }
    for (int i = 0; i < 8; i++) {
        out[4 * i] = (unsigned char)(c->h[i] >> 24);
        out[4 * i + 1] = (unsigned char)(c->h[i] >> 16);
        out[4 * i + 2] = (unsigned char)(c->h[i] >> 8);
        out[4 * i + 3] = (unsigned char)c->h[i];
    }
}

static void lg_hmac(const unsigned char *key, unsigned klen,
                    const unsigned char *msg, unsigned mlen,
                    unsigned char out[32]) {
    unsigned char k[64], ipad[64], opad[64], inner[32];
    struct lg_sha c;
    for (unsigned i = 0; i < 64; i++) k[i] = 0;
    if (klen > 64) {
        lg_sha_init(&c);
        lg_sha_update(&c, key, klen);
        lg_sha_final(&c, k);
    } else {
        for (unsigned i = 0; i < klen; i++) k[i] = key[i];
    }
    for (unsigned i = 0; i < 64; i++) { ipad[i] = k[i] ^ 0x36; opad[i] = k[i] ^ 0x5c; }
    lg_sha_init(&c);
    lg_sha_update(&c, ipad, 64);
    lg_sha_update(&c, msg, mlen);
    lg_sha_final(&c, inner);
    lg_sha_init(&c);
    lg_sha_update(&c, opad, 64);
    lg_sha_update(&c, inner, 32);
    lg_sha_final(&c, out);
}

static void lg_pbkdf2(const char *pass, unsigned plen,
                      const unsigned char *salt, unsigned slen,
                      unsigned rounds, unsigned char out[32]) {
    unsigned char msg[256], u[32], t[32];
    unsigned mlen = 0;
    for (unsigned i = 0; i < slen && mlen < sizeof(msg) - 4; i++) msg[mlen++] = salt[i];
    msg[mlen++] = 0; msg[mlen++] = 0; msg[mlen++] = 0; msg[mlen++] = 1;
    lg_hmac((const unsigned char *)pass, plen, msg, mlen, u);
    for (int i = 0; i < 32; i++) t[i] = u[i];
    for (unsigned r = 1; r < rounds; r++) {
        lg_hmac((const unsigned char *)pass, plen, u, 32, u);
        for (int i = 0; i < 32; i++) t[i] ^= u[i];
    }
    for (int i = 0; i < 32; i++) out[i] = t[i];
}

static unsigned long lg_strlen(const char *s) {
    unsigned long n = 0;
    while (s[n]) n++;
    return n;
}

static void lg_write(const char *s) {
    lg_syscall6(LG_SYS_write, 1, (long)s, (long)lg_strlen(s), 0, 0, 0);
}

static int lg_streq(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

static int lg_hexval(int c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

static int lg_hex2(const char *s, unsigned char *out, unsigned cap, unsigned *len) {
    unsigned n = 0;
    while (s[0] && s[1]) {
        int hi = lg_hexval(s[0]), lo = lg_hexval(s[1]);
        if (hi < 0 || lo < 0 || n >= cap) return -1;
        out[n++] = (unsigned char)((hi << 4) | lo);
        s += 2;
    }
    *len = n;
    return s[0] ? -1 : 0;
}

static int lg_read_file(const char *path, char *buf, unsigned cap) {
    long fd = lg_syscall6(LG_SYS_open, (long)path, 0, 0, 0, 0, 0);
    unsigned n = 0;
    if (fd < 0) return -1;
    for (;;) {
        long r;
        if (n + 1 >= cap) { lg_syscall6(LG_SYS_close, fd, 0, 0, 0, 0, 0); return -1; }
        r = lg_syscall6(LG_SYS_read, fd, (long)(buf + n), cap - 1 - n, 0, 0, 0);
        if (r < 0) { lg_syscall6(LG_SYS_close, fd, 0, 0, 0, 0, 0); return -1; }
        if (r == 0) break;
        n += (unsigned)r;
    }
    lg_syscall6(LG_SYS_close, fd, 0, 0, 0, 0, 0);
    buf[n] = 0;
    return (int)n;
}

/* Terminal control: canonical mode with kernel echo for the user name,
 * echo disabled around the password so it never reaches the screen.
 * The kernel discipline still does the erase editing while echo is off. */
#define LG_ISIG   0x0001
#define LG_ICANON 0x0002
#define LG_ECHO   0x0008
#define LG_ECHOE  0x0010
#define LG_ECHOK  0x0020
#define LG_ECHOCTL 0x0200

static unsigned lg_lflag(const unsigned char *tio) {
    return (unsigned)tio[12] | ((unsigned)tio[13] << 8) |
           ((unsigned)tio[14] << 16) | ((unsigned)tio[15] << 24);
}

static void lg_set_lflag(unsigned char *tio, unsigned v) {
    tio[12] = (unsigned char)v;
    tio[13] = (unsigned char)(v >> 8);
    tio[14] = (unsigned char)(v >> 16);
    tio[15] = (unsigned char)(v >> 24);
}

static int lg_get_tio(unsigned char *tio) {
    return lg_syscall6(LG_SYS_ioctl, 0, 0x5401 /* TCGETS */, (long)tio, 0, 0, 0) < 0 ? -1 : 0;
}

static void lg_set_tio(unsigned char *tio) {
    lg_syscall6(LG_SYS_ioctl, 0, 0x5402 /* TCSETS */, (long)tio, 0, 0, 0);
}

static int lg_read_line(char *buf, unsigned cap, int secret) {
    unsigned n = 0;
    unsigned char tio[36];
    int restore = secret && lg_get_tio(tio) == 0;
    if (restore) {
        lg_set_lflag(tio, lg_lflag(tio) & ~(LG_ECHO | LG_ECHOE | LG_ECHOK));
        lg_set_tio(tio);
    }
    while (n + 1 < cap) {
        char c;
        long r;
        for (;;) {
            r = lg_syscall6(LG_SYS_read, 0, (long)&c, 1, 0, 0, 0);
            if (r > 0) break;
            if (r == 0) { buf[n] = 0; return (int)n; }
            lg_syscall6(LG_SYS_nanosleep, 0, 0, 0, 0, 0, 0);
        }
        if (c == '\n') break;
        buf[n++] = c;
    }
    buf[n] = 0;
    if (restore) {
        lg_set_lflag(tio, lg_lflag(tio) | LG_ECHO | LG_ECHOE | LG_ECHOK);
        lg_set_tio(tio);
    }
    return (int)n;
}

/* Field i of a colon-separated line, copied into out (empty at end). */
static const char *lg_field(const char *line, int idx, char *out, unsigned cap) {
    unsigned n = 0;
    while (idx > 0) {
        while (*line && *line != ':') line++;
        if (!*line) return 0;
        line++;
        idx--;
    }
    while (*line && *line != ':' && *line != '\n') {
        if (n + 1 < cap) out[n++] = *line;
        line++;
    }
    out[n] = 0;
    return out;
}

static int lg_parse_uint(const char *s, unsigned *out) {
    unsigned v = 0;
    if (!*s) return -1;
    while (*s) {
        if (*s < '0' || *s > '9') return -1;
        v = v * 10 + (unsigned)(*s - '0');
        s++;
    }
    *out = v;
    return 0;
}

static int lg_find_user(const char *user, unsigned *uid, unsigned *gid,
                        char *shell, unsigned scap) {
    static char data[8192];
    char f[512];
    const char *p;
    if (lg_read_file("etc/passwd", data, sizeof(data)) < 0) return -1;
    for (p = data; *p; ) {
        const char *nl = p;
        while (*nl && *nl != '\n') nl++;
        if (lg_field(p, 0, f, sizeof(f)) && lg_streq(f, user)) {
            if (!lg_field(p, 2, f, sizeof(f)) || lg_parse_uint(f, uid) < 0) return -1;
            if (!lg_field(p, 3, f, sizeof(f)) || lg_parse_uint(f, gid) < 0) return -1;
            if (!lg_field(p, 6, shell, scap) || !shell[0]) return -1;
            return 0;
        }
        p = *nl ? nl + 1 : nl;
    }
    return -1;
}

static int lg_shadow_hash(const char *user, char *hash, unsigned cap) {
    static char data[8192];
    char f[512];
    const char *p;
    if (lg_read_file("etc/shadow", data, sizeof(data)) < 0) return -1;
    for (p = data; *p; ) {
        const char *nl = p;
        while (*nl && *nl != '\n') nl++;
        if (lg_field(p, 0, f, sizeof(f)) && lg_streq(f, user)) {
            if (!lg_field(p, 1, hash, cap)) return -1;
            return 0;
        }
        p = *nl ? nl + 1 : nl;
    }
    return -1;
}

static int lg_member(const char *list, const char *user) {
    char name[64];
    while (*list) {
        unsigned n = 0;
        while (*list && *list != ',') {
            if (n + 1 < sizeof(name)) name[n++] = *list;
            list++;
        }
        name[n] = 0;
        if (lg_streq(name, user)) return 1;
        if (*list == ',') list++;
    }
    return 0;
}

static int lg_collect_groups(const char *user, unsigned primary,
                             unsigned *out, int cap) {
    static char data[8192];
    char f[512];
    const char *p;
    int n = 0;
    out[n++] = primary;
    if (lg_read_file("etc/group", data, sizeof(data)) < 0) return n;
    for (p = data; *p; ) {
        const char *nl = p;
        while (*nl && *nl != '\n') nl++;
        if (lg_field(p, 0, f, sizeof(f)) && f[0] &&
            lg_field(p, 2, f, sizeof(f))) {
            unsigned g;
            if (lg_parse_uint(f, &g) == 0 && g != primary &&
                lg_field(p, 3, f, sizeof(f)) && lg_member(f, user) && n < cap)
                out[n++] = g;
        }
        p = *nl ? nl + 1 : nl;
    }
    return n;
}

static int lg_verify(const char *user, const char *pass) {
    char hash[256];
    const char *p;
    unsigned rounds;
    unsigned char salt[128], want[64], got[32];
    unsigned slen = 0, wlen = 0;
    if (lg_shadow_hash(user, hash, sizeof(hash)) < 0) return -1;
    p = hash;
    if (p[0] != '$') return -1;
    {
        static const char tag[] = "$pbkdf2-sha256$";
        unsigned i = 0;
        while (tag[i]) { if (p[i] != tag[i]) return -1; i++; }
        p += i;
    }
    {
        char num[16];
        unsigned n = 0;
        while (*p && *p != '$' && n + 1 < sizeof(num)) num[n++] = *p++;
        num[n] = 0;
        if (lg_parse_uint(num, &rounds) < 0 || rounds < 1000) return -1;
    }
    if (*p++ != '$') return -1;
    {
        char hex[300];
        unsigned n = 0;
        while (*p && *p != '$' && n + 1 < sizeof(hex)) hex[n++] = *p++;
        hex[n] = 0;
        if (lg_hex2(hex, salt, sizeof(salt), &slen) < 0) return -1;
    }
    if (*p++ != '$') return -1;
    if (lg_hex2(p, want, sizeof(want), &wlen) < 0 || wlen != 32) return -1;
    lg_pbkdf2(pass, (unsigned)lg_strlen(pass), salt, slen, rounds, got);
    {
        unsigned char diff = 0;
        unsigned i;
        if (wlen != 32) return -1;
        for (i = 0; i < 32; i++) diff |= got[i] ^ want[i];
        return diff == 0 ? 0 : -1;
    }
}

void lg_entry(long argc, char **argv) {
    char user[64], pass[128], shell[256];
    unsigned uid = 0, gid = 0, groups[LG_NGROUPS];
    int ngroups;
    if (lg_syscall6(LG_SYS_geteuid, 0, 0, 0, 0, 0, 0) != 0) {
        lg_write("login: must be run as root\n");
        lg_syscall6(LG_SYS_exit, 1, 0, 0, 0, 0, 0);
    }
    {
        unsigned char tio[36];
        if (lg_get_tio(tio) == 0) {
            lg_set_lflag(tio, lg_lflag(tio) | LG_ISIG | LG_ICANON | LG_ECHO | LG_ECHOE | LG_ECHOK | LG_ECHOCTL);
            lg_set_tio(tio);
        }
    }
    if (argc > 1 && argv[1] && argv[1][0]) {
        unsigned n = 0;
        while (argv[1][n] && n + 1 < sizeof(user)) { user[n] = argv[1][n]; n++; }
        user[n] = 0;
    } else {
        lg_write("login: ");
        lg_read_line(user, sizeof(user), 0);
    }
    lg_write("Password: ");
    lg_read_line(pass, sizeof(pass), 1);
    lg_write("\n");
    if (!user[0] || lg_find_user(user, &uid, &gid, shell, sizeof(shell)) < 0 ||
        lg_verify(user, pass) < 0) {
        lg_write("Login incorrect\n");
        lg_syscall6(LG_SYS_exit, 1, 0, 0, 0, 0, 0);
    }
    ngroups = lg_collect_groups(user, gid, groups, LG_NGROUPS);
    /* Hand the verified identity to the native shell (MINIOS_SYS_LOGIN):
     * it adopts it when it regains control and every builtin keeps working
     * under that account until `exit`. When a session is already active
     * (or the kernel refuses) fall back to the minimal ring-3 shell. */
    if (lg_syscall6(LG_SYS_login, uid, gid, (long)groups, ngroups, 0, 0) == 0)
        lg_syscall6(LG_SYS_exit, 0, 0, 0, 0, 0, 0);
    if (lg_syscall6(LG_SYS_setgroups, ngroups, (long)groups, 0, 0, 0, 0) != 0 ||
        lg_syscall6(LG_SYS_setgid, gid, 0, 0, 0, 0, 0) != 0 ||
        lg_syscall6(LG_SYS_setuid, uid, 0, 0, 0, 0, 0) != 0) {
        lg_write("login: cannot set identity\n");
        lg_syscall6(LG_SYS_exit, 1, 0, 0, 0, 0, 0);
    }
    {
        char *nargv[2];
        nargv[0] = shell;
        nargv[1] = 0;
        {
            long rc = lg_syscall6(LG_SYS_execve, (long)shell, (long)nargv, 0, 0, 0, 0);
            char num[16];
            unsigned n = 15;
            num[n] = 0;
            num[--n] = (char)('0' + (-rc) % 10);
            if (-rc >= 10) num[--n] = (char)('0' + ((-rc) / 10) % 10);
            lg_write("login: exec ");
            lg_write(shell);
            lg_write(" failed: -");
            lg_write(&num[n]);
            lg_write("\n");
        }
    }
    lg_syscall6(LG_SYS_exit, 1, 0, 0, 0, 0, 0);
}


MINIOS_ENTRY(lg_entry)
