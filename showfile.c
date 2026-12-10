#include <stdio.h>
#include <stdlib.h>
int main(int argc, char *argv[])
{
    FILE *f;
    int c, n, lines = 0;
    if (argc != 3) {
        fprintf(stderr, "Usage: %s filename N\n", argv[0]);
        return 1;
    }
    n = atoi(argv[2]);
    f = fopen(argv[1], "r");
    if (f == NULL) {
        perror(argv[1]);
        return 1;
    }
    while ((c = fgetc(f)) != EOF) {
        if (putc(c, stdout) == EOF) {
            perror("putc");
            fclose(f);
            return 1;
        }
        if (c == '\n') {
            lines++;
            if (n > 0 && lines % n == 0) {
                printf("press Enter");
                fflush(stdout);
                if (getchar() == EOF)
                    break;
            }
        }
    }
    if (ferror(f)) {
        perror("fgetc");
        fclose(f);
        return 1;
    }
    if (fclose(f) == EOF) {
        perror("fclose");
        return 1;
    }
    return 0;
}
