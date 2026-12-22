/* sort.c - command path sort: sort [-r] [-u] [-n] [file...]
 * Reads every line of the files (or standard input), sorts them bytewise
 * (-n numerically by leading integer), and prints them.  -r reverses the
 * order, -u drops lines equal to the previous one.  Input is held in one
 * buffer of SORT_MAX_BYTES and at most SORT_MAX_LINES lines; more than that is
 * reported and makes the exit status 2 instead of sorting a truncated set. */

int printf();
int strcmp();
void *fopen();
int fclose();
int fread();
int read();
int putchar();
void *malloc();
void free();

#define SORT_MAX_BYTES 8388608
#define SORT_MAX_LINES 262144
#define SORT_CHUNK 4096
#define SORT_FAIL 2

int sort_num(char *s) {
    int v = 0;
    int neg = 0;
    int i = 0;
    while (s[i] == ' ') i++;
    if (s[i] == '-') { neg = 1; i++; }
    while (s[i] >= '0' && s[i] <= '9') {
        v = v * 10 + (s[i] - '0');
        i++;
    }
    return neg ? -v : v;
}

int sort_cmp(char *a, char *b, int numeric) {
    if (numeric) {
        int x = sort_num(a);
        int y = sort_num(b);
        if (x != y) return x < y ? -1 : 1;
    }
    return strcmp(a, b);
}

int sort_load(char *name, int use_stdin, char *buf, int used) {
    void *in = use_stdin ? 0 : fopen(name, "r");
    int n;
    if (!in && !use_stdin) {
        printf("sort: cannot open %s\n", name);
        return -1;
    }
    while ((n = use_stdin ? read(0, buf + used, SORT_CHUNK) : fread(buf + used, 1, SORT_CHUNK, in)) > 0) {
        used += n;
        if (used + SORT_CHUNK + 1 > SORT_MAX_BYTES) {
            printf("sort: input too large\n");
            if (!use_stdin) fclose(in);
            return -1;
        }
    }
    if (!use_stdin) fclose(in);
    return used;
}

int main(int argc, char **argv) {
    int reverse = 0;
    int unique = 0;
    int numeric = 0;
    int first = 1;
    int used = 0;
    int count = 0;
    int i;
    int j;
    char *buf;
    char **lines;
    while (first < argc && argv[first][0] == '-' && argv[first][1] != 0) {
        int k = 1;
        while (argv[first][k] != 0) {
            if (argv[first][k] == 'r') reverse = 1;
            else if (argv[first][k] == 'u') unique = 1;
            else if (argv[first][k] == 'n') numeric = 1;
            else {
                printf("sort: unknown option -");
                putchar(argv[first][k]);
                putchar('\n');
                return SORT_FAIL;
            }
            k++;
        }
        first++;
    }
    buf = malloc(SORT_MAX_BYTES);
    lines = malloc(SORT_MAX_LINES * 8);
    if (!buf || !lines) {
        printf("sort: out of memory\n");
        return SORT_FAIL;
    }
    if (first >= argc) {
        used = sort_load("", 1, buf, used);
        if (used < 0) return SORT_FAIL;
    }
    for (i = first; i < argc; i++) {
        used = sort_load(argv[i], 0, buf, used);
        if (used < 0) return SORT_FAIL;
    }
    buf[used] = 0;
    i = 0;
    while (i < used) {
        if (count >= SORT_MAX_LINES) {
            printf("sort: too many lines\n");
            return SORT_FAIL;
        }
        lines[count] = buf + i;
        count++;
        while (i < used && buf[i] != '\n') i++;
        buf[i] = 0;
        i++;
    }
    for (i = 1; i < count; i++) {
        char *cur = lines[i];
        j = i - 1;
        while (j >= 0 && sort_cmp(lines[j], cur, numeric) > 0) {
            lines[j + 1] = lines[j];
            j--;
        }
        lines[j + 1] = cur;
    }
    for (i = 0; i < count; i++) {
        int idx = reverse ? count - 1 - i : i;
        int prev = reverse ? idx + 1 : idx - 1;
        char *p = lines[idx];
        if (unique && i > 0 && sort_cmp(lines[prev], p, numeric) == 0 && strcmp(lines[prev], p) == 0) continue;
        while (*p) { putchar(*p); p++; }
        putchar('\n');
    }
    return 0;
}
