#include <stdio.h>
int main(int argc, char *argv[])
{
    FILE *f;
    int c;
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }
    f = fopen(argv[1], "w");
    if (f == NULL) {
        perror(argv[1]);
        return 1;
    }
    printf("Enter text, press Ctrl-F to finish:\n");
    while ((c = getc(stdin)) != 6) {
        if (c == EOF)
            break;
        if (putc(c, f) == EOF) {
            perror("putc");
            fclose(f);
            return 1;
        }
    }
    if (fclose(f) == EOF) {
        perror("fclose");
        return 1;
    }
    printf("Text saved to %s\n", argv[1]);
    return 0;
}
