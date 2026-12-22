/* grep.c - command path fixed-string search: grep [-n] [-c] [-v] [-i] pat file...
 * Prints each line containing the pattern as a plain substring (no regular
 * expressions).  -n prefixes line numbers, -c prints only the match count,
 * -v selects the lines that do not match, -i ignores ASCII case.  With several
 * files every line is prefixed by its file name.  Lines longer than
 * GREP_LINE_MAX - 1 bytes are examined in pieces.  The file is read in chunks
 * and split into lines here (with no file it searches standard input), because the command-path libc has no fgets.  Exit status follows grep:
 * 0 when a line was selected, 1 when none was, 2 on a usage or open error. */

int printf();
int strcmp();
int strlen();
void *fopen();
int fclose();
int fread();
int read();

#define GREP_LINE_MAX 1024
#define GREP_CHUNK 4096
#define GREP_OPT_N 1
#define GREP_OPT_C 2
#define GREP_OPT_V 4
#define GREP_OPT_I 8
#define GREP_MATCH 0
#define GREP_NOMATCH 1
#define GREP_ERROR 2
#define GREP_CASE_GAP 32

int grep_lower(int c) {
    if (c >= 'A' && c <= 'Z') return c + GREP_CASE_GAP;
    return c;
}

int grep_contains(char *line, char *pat, int fold) {
    int n = strlen(line);
    int m = strlen(pat);
    int i;
    int j;
    if (m == 0) return 1;
    for (i = 0; i + m <= n; i++) {
        for (j = 0; j < m; j++) {
            int a = line[i + j];
            int b = pat[j];
            if (fold) {
                a = grep_lower(a);
                b = grep_lower(b);
            }
            if (a != b) break;
        }
        if (j == m) return 1;
    }
    return 0;
}

int grep_line(char *line, char *pat, int flags, char *name, int number, int multi) {
    int hit = grep_contains(line, pat, flags & GREP_OPT_I);
    if (flags & GREP_OPT_V) hit = !hit;
    if (!hit) return 0;
    if (flags & GREP_OPT_C) return 1;
    if (multi) printf("%s:", name);
    if (flags & GREP_OPT_N) printf("%d:", number);
    printf("%s\n", line);
    return 1;
}

int main(int argc, char **argv) {
    int flags = 0;
    int first = 1;
    int i;
    int selected_any = 0;
    int status = GREP_NOMATCH;
    char *pat;
    int multi;
    int stdin_mode;
    char line[GREP_LINE_MAX];
    char chunk[GREP_CHUNK];
    while (first < argc && argv[first][0] == '-' && argv[first][1] != 0) {
        char *f = argv[first];
        int k;
        for (k = 1; f[k] != 0; k++) {
            if (f[k] == 'n') flags = flags | GREP_OPT_N;
            else if (f[k] == 'c') flags = flags | GREP_OPT_C;
            else if (f[k] == 'v') flags = flags | GREP_OPT_V;
            else if (f[k] == 'i') flags = flags | GREP_OPT_I;
            else {
                printf("grep: unknown option %s\n", f);
                return GREP_ERROR;
            }
        }
        first++;
    }
    if (argc - first < 1) {
        printf("usage: grep [-n] [-c] [-v] [-i] <pattern> [file]...\n");
        return GREP_ERROR;
    }
    pat = argv[first];
    stdin_mode = argc - first == 1;
    multi = argc - first - 1 > 1;
    for (i = first + 1; stdin_mode ? i == first + 1 : i < argc; i++) {
        void *in = stdin_mode ? 0 : fopen(argv[i], "r");
        char *fname = stdin_mode ? "" : argv[i];
        int number = 0;
        int count = 0;
        int llen = 0;
        int n;
        if (!in && !stdin_mode) {
            printf("grep: cannot open %s\n", argv[i]);
            status = GREP_ERROR;
            continue;
        }
        while ((n = stdin_mode ? read(0, chunk, GREP_CHUNK) : fread(chunk, 1, GREP_CHUNK, in)) > 0) {
            int k;
            for (k = 0; k < n; k++) {
                if (chunk[k] != '\n') {
                    line[llen] = chunk[k];
                    llen++;
                }
                if (chunk[k] == '\n' || llen == GREP_LINE_MAX - 1) {
                    line[llen] = 0;
                    number++;
                    count = count + grep_line(line, pat, flags, fname, number, multi);
                    llen = 0;
                }
            }
        }
        if (llen > 0) {
            line[llen] = 0;
            number++;
            count = count + grep_line(line, pat, flags, fname, number, multi);
        }
        if (!stdin_mode) fclose(in);
        if (count > 0) selected_any = 1;
        if (flags & GREP_OPT_C) {
            if (multi) printf("%s:", fname);
            printf("%d\n", count);
        }
    }
    if (status == GREP_ERROR) return GREP_ERROR;
    return selected_any ? GREP_MATCH : GREP_NOMATCH;
}
