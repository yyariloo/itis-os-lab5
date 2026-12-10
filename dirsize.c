#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

struct info {
    int count;
    long long total;
    long long maxsize;
    char largest[1024];
};

void report(FILE *out, const char *name, struct info *s)
{
    printf("%-15s files: %-4d total: %-8lld bytes, largest: %s\n",
           name, s->count, s->total, s->count > 0 ? s->largest : "-");
    fprintf(out, "%-15s files: %-4d total: %-8lld bytes, largest: %s\n",
            name, s->count, s->total, s->count > 0 ? s->largest : "-");
}

void walk(const char *dir, struct info *s)
{
    DIR *d = opendir(dir);
    struct dirent *e;
    struct stat st;
    char path[1024];
    if (d == NULL) {
        perror(dir);
        return;
    }
    while ((e = readdir(d)) != NULL) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0)
            continue;
        snprintf(path, sizeof(path), "%s/%s", dir, e->d_name);
        if (stat(path, &st) != 0) {
            perror(path);
            continue;
        }
        if (S_ISDIR(st.st_mode))
            walk(path, s);
        else if (S_ISREG(st.st_mode)) {
            s->count++;
            s->total += st.st_size;
            if (st.st_size > s->maxsize) {
                s->maxsize = st.st_size;
                snprintf(s->largest, sizeof(s->largest), "%s", path);
            }
        }
    }
    closedir(d);
}

int main(int argc, char *argv[])
{
    DIR *d;
    struct dirent *e;
    struct stat st;
    struct info s;
    char path[1024];
    FILE *out;
    if (argc != 3) {
        fprintf(stderr, "Usage: %s directory report_file\n", argv[0]);
        return 1;
    }
    out = fopen(argv[2], "w");
    if (out == NULL) {
        perror(argv[2]);
        return 1;
    }
    d = opendir(argv[1]);
    if (d == NULL) {
        perror(argv[1]);
        fclose(out);
        return 1;
    }
    memset(&s, 0, sizeof(s));
    while ((e = readdir(d)) != NULL) {
        snprintf(path, sizeof(path), "%s/%s", argv[1], e->d_name);
        if (stat(path, &st) != 0)
            continue;
        if (S_ISREG(st.st_mode)) {
            s.count++;
            s.total += st.st_size;
            if (st.st_size > s.maxsize) {
                s.maxsize = st.st_size;
                snprintf(s.largest, sizeof(s.largest), "%s", path);
            }
        }
    }
    report(out, argv[1], &s);
    rewinddir(d);
    while ((e = readdir(d)) != NULL) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0)
            continue;
        snprintf(path, sizeof(path), "%s/%s", argv[1], e->d_name);
        if (stat(path, &st) != 0)
            continue;
        if (S_ISDIR(st.st_mode)) {
            memset(&s, 0, sizeof(s));
            walk(path, &s);
            report(out, e->d_name, &s);
        }
    }
    closedir(d);
    if (fclose(out) == EOF) {
        perror("fclose");
        return 1;
    }
    return 0;
}
