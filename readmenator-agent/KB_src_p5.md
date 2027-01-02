# Subsystem: src (page 5 of 5)
Previous: [KB_src_p4.md](KB_src_p4.md)

## progs/src/w1.c
- Layer: utility
- Language: c
- Symbols:
  - `main` (function, line 3) `int main(void)`
  - `write` (function, line 1) `int write(int fd, char *buf, int n);`

## progs/src/wc.c
- Doc: command path line, word and byte counter: wc [-l] [-w] [-c] file...
- Layer: utility
- Language: c
- Symbols:
  - `wc_is_space` (function, line 19) `int wc_is_space(int c)`
  - `wc_flag` (function, line 23) `int wc_flag(char *arg)`
  - `wc_print` (function, line 30) `void wc_print(int flags, int lines, int words, int bytes, char *name)`
  - `main` (function, line 37) `int main(int argc, char **argv)`
  - `printf` (function, line 6) `int printf();`
  - `strcmp` (function, line 7) `int strcmp();`
  - `fopen` (function, line 8) `void *fopen();`
  - `fclose` (function, line 9) `int fclose();`
  - `fread` (function, line 10) `int fread();`
  - `read` (function, line 11) `int read();`
  - `WC_BUF_SIZE` (macro, line 13) `#define WC_BUF_SIZE`
  - `WC_FAIL` (macro, line 14) `#define WC_FAIL`
  - `WC_FLAG_LINES` (macro, line 15) `#define WC_FLAG_LINES`
  - `WC_FLAG_WORDS` (macro, line 16) `#define WC_FLAG_WORDS`
  - `WC_FLAG_BYTES` (macro, line 17) `#define WC_FLAG_BYTES`

