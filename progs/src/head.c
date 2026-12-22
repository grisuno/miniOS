/* head.c - command path head: head [-n N] file...
 * Prints the first N lines (default 10) of each file, streaming through a
 * fixed buffer.  With several files each is introduced by a "==> name <=="
 * banner.  N must be a non-negative decimal number; anything else is a usage
 * error.  With no file it reads standard input.  An unreadable file is reported and makes the exit status 1. */

int printf();
int strcmp();
void *fopen();
int fclose();
int fread();
int read();
int putchar();

#define HEAD_BUF_SIZE 4096
#define HEAD_DEFAULT_LINES 10
#define HEAD_FAIL 1
#define HEAD_MAX_LINES 1000000000

int head_parse(char *s) {
    int v = 0;
    int i = 0;
    if (s[0] == 0) return -1;
    while (s[i] != 0) {
        if (s[i] < '0' || s[i] > '9') return -1;
        if (v > HEAD_MAX_LINES / 10) return -1;
        v = v * 10 + (s[i] - '0');
        i++;
    }
    return v;
}

int head_file(char *name, int limit, int use_stdin) {
    void *in = use_stdin ? 0 : fopen(name, "r");
    char buf[HEAD_BUF_SIZE];
    int seen = 0;
    int n;
    if (!in && !use_stdin) {
        printf("head: cannot open %s\n", name);
        return HEAD_FAIL;
    }
    while (seen < limit && (n = use_stdin ? read(0, buf, HEAD_BUF_SIZE) : fread(buf, 1, HEAD_BUF_SIZE, in)) > 0) {
        int k;
        int end = n;
        for (k = 0; k < n; k++) {
            if (buf[k] == '\n') {
                seen++;
                if (seen >= limit) {
                    end = k + 1;
                    break;
                }
            }
        }
        for (k = 0; k < end; k++) putchar(buf[k]);
    }
    if (!use_stdin) fclose(in);
    return 0;
}

int main(int argc, char **argv) {
    int limit = HEAD_DEFAULT_LINES;
    int first = 1;
    int i;
    int status = 0;
    if (argc > 2 && strcmp(argv[1], "-n") == 0) {
        limit = head_parse(argv[2]);
        if (limit < 0) {
            printf("head: bad line count %s\n", argv[2]);
            return HEAD_FAIL;
        }
        first = 3;
    }
    if (first >= argc) return head_file("", limit, 1);
    for (i = first; i < argc; i++) {
        if (argc - first > 1) printf("==> %s <==\n", argv[i]);
        if (head_file(argv[i], limit, 0) != 0) status = HEAD_FAIL;
    }
    return status;
}
