/* wc.c - command path line, word and byte counter: wc [-l] [-w] [-c] file...
 * Counts stream through a fixed buffer, so file size is unbounded.  With no
 * flag all three counts print.  With no file it counts standard input.  A file that cannot be opened is reported and
 * makes the exit status 1; the remaining files are still counted. */

int printf();
int strcmp();
void *fopen();
int fclose();
int fread();
int read();

#define WC_BUF_SIZE 4096
#define WC_FAIL 1
#define WC_FLAG_LINES 1
#define WC_FLAG_WORDS 2
#define WC_FLAG_BYTES 4

int wc_is_space(int c) {
    return c == ' ' || c == '\n' || c == '\t' || c == '\r';
}

int wc_flag(char *arg) {
    if (strcmp(arg, "-l") == 0) return WC_FLAG_LINES;
    if (strcmp(arg, "-w") == 0) return WC_FLAG_WORDS;
    if (strcmp(arg, "-c") == 0) return WC_FLAG_BYTES;
    return 0;
}

void wc_print(int flags, int lines, int words, int bytes, char *name) {
    if (flags & WC_FLAG_LINES) printf("%d ", lines);
    if (flags & WC_FLAG_WORDS) printf("%d ", words);
    if (flags & WC_FLAG_BYTES) printf("%d ", bytes);
    printf("%s\n", name);
}

int main(int argc, char **argv) {
    int flags = 0;
    int first = 1;
    int i;
    int status = 0;
    int nfiles = 0;
    int stdin_mode;
    int tl = 0;
    int tw = 0;
    int tb = 0;
    char buf[WC_BUF_SIZE];
    for (i = 1; i < argc; i++) {
        int f = wc_flag(argv[i]);
        if (!f) break;
        flags = flags | f;
        first = i + 1;
    }
    if (flags == 0) flags = WC_FLAG_LINES | WC_FLAG_WORDS | WC_FLAG_BYTES;
    stdin_mode = first >= argc;
    for (i = first; stdin_mode ? i == first : i < argc; i++) {
        void *in = stdin_mode ? 0 : fopen(argv[i], "r");
        int lines = 0;
        int words = 0;
        int bytes = 0;
        int inword = 0;
        int n;
        if (!in && !stdin_mode) {
            printf("wc: cannot open %s\n", argv[i]);
            status = WC_FAIL;
            continue;
        }
        while ((n = stdin_mode ? read(0, buf, WC_BUF_SIZE) : fread(buf, 1, WC_BUF_SIZE, in)) > 0) {
            int k;
            bytes = bytes + n;
            for (k = 0; k < n; k++) {
                if (buf[k] == '\n') lines++;
                if (wc_is_space(buf[k])) {
                    inword = 0;
                } else if (!inword) {
                    inword = 1;
                    words++;
                }
            }
        }
        if (!stdin_mode) fclose(in);
        wc_print(flags, lines, words, bytes, stdin_mode ? "" : argv[i]);
        tl = tl + lines;
        tw = tw + words;
        tb = tb + bytes;
        nfiles++;
    }
    if (nfiles > 1) wc_print(flags, tl, tw, tb, "total");
    return status;
}
