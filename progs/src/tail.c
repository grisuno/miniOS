/* tail.c - command path tail: tail [-n N] file...
 * Prints the last N lines (default 10) of each file.  The file is read whole
 * into a heap buffer bounded by TAIL_MAX_BYTES (a larger file is rejected
 * rather than silently truncated), the newlines are counted, and the output
 * starts after the line that leaves exactly N lines.  A file whose last line
 * has no newline still counts that line. */

void *malloc();
void free();
int printf();
int strcmp();
int putchar();
void *fopen();
int fclose();
int fread();
int read();
int fseek();
int ftell();
void rewind();

#define TAIL_DEFAULT_LINES 10
#define TAIL_FAIL 1
#define TAIL_MAX_LINES 1000000000
#define TAIL_MAX_BYTES 16777216
#define TAIL_SEEK_END 2

int tail_parse(char *s) {
    int v = 0;
    int i = 0;
    if (s[0] == 0) return -1;
    while (s[i] != 0) {
        if (s[i] < '0' || s[i] > '9') return -1;
        if (v > TAIL_MAX_LINES / 10) return -1;
        v = v * 10 + (s[i] - '0');
        i++;
    }
    return v;
}

int tail_file(char *name, int limit, int use_stdin) {
    void *in = use_stdin ? 0 : fopen(name, "r");
    char *buf;
    int size;
    int got;
    int k;
    int lines = 0;
    int start;
    if (!in && !use_stdin) {
        printf("tail: cannot open %s\n", name);
        return TAIL_FAIL;
    }
    if (use_stdin) {
        size = TAIL_MAX_BYTES;
    } else {
        fseek(in, 0, TAIL_SEEK_END);
        size = ftell(in);
        rewind(in);
    }
    if (size < 0 || size > TAIL_MAX_BYTES) {
        fclose(in);
        printf("tail: %s is too large\n", name);
        return TAIL_FAIL;
    }
    if (size == 0 || limit == 0) {
        if (!use_stdin) fclose(in);
        return 0;
    }
    buf = malloc(size);
    if (!buf) {
        if (!use_stdin) fclose(in);
        printf("tail: out of memory\n");
        return TAIL_FAIL;
    }
    if (use_stdin) {
        int n;
        got = 0;
        while (got < size && (n = read(0, buf + got, size - got)) > 0) got = got + n;
        size = got;
        if (size == 0) {
            free(buf);
            return 0;
        }
    } else {
        got = fread(buf, 1, size, in);
        fclose(in);
        if (got != size) {
            free(buf);
            printf("tail: read failed on %s\n", name);
            return TAIL_FAIL;
        }
    }
    for (k = 0; k < size; k++) {
        if (buf[k] == '\n' && k != size - 1) lines++;
    }
    lines++;
    start = 0;
    if (lines > limit) {
        int skip = lines - limit;
        for (k = 0; k < size && skip > 0; k++) {
            if (buf[k] == '\n') {
                skip--;
                start = k + 1;
            }
        }
    }
    for (k = start; k < size; k++) putchar(buf[k]);
    free(buf);
    return 0;
}

int main(int argc, char **argv) {
    int limit = TAIL_DEFAULT_LINES;
    int first = 1;
    int i;
    int status = 0;
    if (argc > 2 && strcmp(argv[1], "-n") == 0) {
        limit = tail_parse(argv[2]);
        if (limit < 0) {
            printf("tail: bad line count %s\n", argv[2]);
            return TAIL_FAIL;
        }
        first = 3;
    }
    if (first >= argc) return tail_file("", limit, 1);
    for (i = first; i < argc; i++) {
        if (argc - first > 1) printf("==> %s <==\n", argv[i]);
        if (tail_file(argv[i], limit, 0) != 0) status = TAIL_FAIL;
    }
    return status;
}
