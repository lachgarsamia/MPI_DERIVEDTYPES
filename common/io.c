#include "io.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

static int file_exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

int csv_append_row(const char *path, const char *header, const char *row) {
    int need_header = !file_exists(path);

    FILE *f = fopen(path, "a");
    if (!f) {
        fprintf(stderr, "Failed to open %s: %s\n", path, strerror(errno));
        return 1;
    }

    if (need_header && header && header[0] != '\0') {
        fprintf(f, "%s\n", header);
    }
    fprintf(f, "%s\n", row);

    fclose(f);
    return 0;
}
