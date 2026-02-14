#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "text.h"
#include "report.h"

void process_file(const char *file_path, const char *target) {
    FILE *file = fopen(file_path, "r+");
    if (!file) return;

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    char *buffer = (char*)malloc(size + 1);
    fread(buffer, 1, size, file);
    buffer[size] = '\0';

    int len = strlen(target);
    int count = 0;

    for (long i = 0; i <= size - len; i++) {
        if (strncasecmp(&buffer[i], target, len) == 0) {
            for (int j = 0; j < len; j++) {
                buffer[i + j] = toupper(buffer[i + j]);
            }
            count++;
        }
    }

    if (count > 0) {
        rewind(file);
        fwrite(buffer, 1, size, file);
        fflush(file);
        add_report(file_path, count);
    }

    free(buffer);
    fclose(file);
}
