/* uniq.c - command path uniq: uniq [-c] [-d] [file]
 * Collapses runs of identical adjacent lines.  -c prefixes each line with its
 * run length, -d prints only lines that repeat.  With no file it reads
 * standard input.  A line longer than UNIQ_LINE_MAX is cut at that length. */

int printf();
int strcmp();
void *fopen();
int fclose();
int fread();
int read();
int putchar();

#define UNIQ_LINE_MAX 1024
#define UNIQ_LINE_BUF 1025
#define UNIQ_CHUNK 4096
#define UNIQ_FAIL 1

void uniq_emit(char *line, int run, int count_flag, int dup_flag) {
    if (dup_flag && run < 2) return;
    if (count_flag) printf("%7d ", run);
    printf("%s\n", line);
}

int main(int argc, char **argv) {
    int count_flag = 0;
    int dup_flag = 0;
    int first = 1;
    int use_stdin;
    void *in = 0;
    char chunk[UNIQ_CHUNK];
    char cur[UNIQ_LINE_BUF];
    char prev[UNIQ_LINE_BUF];
    int len = 0;
    int run = 0;
    int n;
    int k;
    int j;
    while (first < argc && argv[first][0] == '-' && argv[first][1] != 0) {
        int m = 1;
        while (argv[first][m] != 0) {
            if (argv[first][m] == 'c') count_flag = 1;
            else if (argv[first][m] == 'd') dup_flag = 1;
            else {
                printf("uniq: unknown option -");
                putchar(argv[first][m]);
                putchar('\n');
                return UNIQ_FAIL;
            }
            m++;
        }
        first++;
    }
    use_stdin = first >= argc;
    if (!use_stdin) {
        in = fopen(argv[first], "r");
        if (!in) {
            printf("uniq: cannot open %s\n", argv[first]);
            return UNIQ_FAIL;
        }
    }
    prev[0] = 0;
    while ((n = use_stdin ? read(0, chunk, UNIQ_CHUNK) : fread(chunk, 1, UNIQ_CHUNK, in)) > 0) {
        for (k = 0; k < n; k++) {
            if (chunk[k] != '\n') {
                if (len < UNIQ_LINE_MAX) { cur[len] = chunk[k]; len++; }
                continue;
            }
            cur[len] = 0;
            if (run > 0 && strcmp(cur, prev) == 0) {
                run++;
            } else {
                if (run > 0) uniq_emit(prev, run, count_flag, dup_flag);
                for (j = 0; j <= len; j++) prev[j] = cur[j];
                run = 1;
            }
            len = 0;
        }
    }
    if (len > 0) {
        cur[len] = 0;
        if (run > 0 && strcmp(cur, prev) == 0) {
            run++;
        } else {
            if (run > 0) uniq_emit(prev, run, count_flag, dup_flag);
            for (j = 0; j <= len; j++) prev[j] = cur[j];
            run = 1;
        }
    }
    if (run > 0) uniq_emit(prev, run, count_flag, dup_flag);
    if (!use_stdin) fclose(in);
    return 0;
}
