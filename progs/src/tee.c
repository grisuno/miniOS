/* tee.c - command path tee: tee [-a] file...
 * Copies standard input to standard output and to every named file.  -a is
 * accepted for compatibility and ignored: the ramdisk file API has no append
 * mode, so each file is replaced.  A file that cannot be created is reported
 * and makes the exit status 1; the others are still written. */

int printf();
void *fopen();
int fclose();
int fwrite();
int read();
int putchar();

#define TEE_CHUNK 4096
#define TEE_MAX_FILES 8
#define TEE_FAIL 1

int main(int argc, char **argv) {
    void *files[TEE_MAX_FILES];
    char buf[TEE_CHUNK];
    int nfiles = 0;
    int status = 0;
    int i;
    int k;
    int n;
    for (i = 1; i < argc; i++) {
        if (argv[i][0] == '-' && argv[i][1] == 'a' && argv[i][2] == 0) continue;
        if (nfiles >= TEE_MAX_FILES) {
            printf("tee: too many files\n");
            return TEE_FAIL;
        }
        files[nfiles] = fopen(argv[i], "w");
        if (!files[nfiles]) {
            printf("tee: cannot create %s\n", argv[i]);
            status = TEE_FAIL;
        } else {
            nfiles++;
        }
    }
    while ((n = read(0, buf, TEE_CHUNK)) > 0) {
        for (k = 0; k < n; k++) putchar(buf[k]);
        for (i = 0; i < nfiles; i++) fwrite(buf, 1, n, files[i]);
    }
    for (i = 0; i < nfiles; i++) fclose(files[i]);
    return status;
}
