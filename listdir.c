#include <stdio.h>
#include <dirent.h>
#include <errno.h>

int print_dir(const char *name)
{
    DIR *d;
    struct dirent *e;
    d = opendir(name);
    if (d == NULL) {
        perror(name);
        return 1;
    }
    printf("%s:\n", name);
    errno = 0;
    while ((e = readdir(d)) != NULL)
        printf("  %s\n", e->d_name);
    if (errno != 0) {
        perror("readdir");
        closedir(d);
        return 1;
    }
    if (closedir(d) == -1) {
        perror("closedir");
        return 1;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s directory\n", argv[0]);
        return 1;
    }
    if (print_dir("."))
        return 1;
    if (print_dir(argv[1]))
        return 1;
    return 0;
}
