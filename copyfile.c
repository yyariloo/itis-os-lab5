#include <stdio.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
    FILE *in, *out;
    struct stat st;
    int c;
    if (argc != 3) {
        fprintf(stderr, "Usage: %s source dest\n", argv[0]);
        return 1;
    }
    in = fopen(argv[1], "r");
    if (in == NULL) {
        perror(argv[1]);
        return 1;
    }
    out = fopen(argv[2], "w");
    if (out == NULL) {
        perror(argv[2]);
        fclose(in);
        return 1;
    }
    while ((c = fgetc(in)) != EOF)
        if (fputc(c, out) == EOF) {
            perror("fputc");
            fclose(in);
            fclose(out);
            return 1;
        }
    if (ferror(in)) {
        perror("fgetc");
        fclose(in);
        fclose(out);
        return 1;
    }
    if (fclose(in) == EOF || fclose(out) == EOF) {
        perror("fclose");
        return 1;
    }
    if (stat(argv[1], &st) != 0) {
        perror("stat");
        return 1;
    }
    if (chmod(argv[2], st.st_mode & 07777) != 0) {
        perror("chmod");
        return 1;
    }
    printf("%s copied to %s\n", argv[1], argv[2]);
    return 0;
}
