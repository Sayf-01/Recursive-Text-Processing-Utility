#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "report.h"

typedef struct {
    char *file_name;
    int count;
} FileReport;

FileReport *reports = NULL;
int report_count = 0;

void add_report(const char *file_path, int count) {
    reports = realloc(reports, sizeof(FileReport) * (report_count + 1));
    reports[report_count].file_name = strdup(file_path);
    reports[report_count].count = count;
    report_count++;
}

int compare_reports(const void *a, const void *b) {
    return ((FileReport*)b)->count - ((FileReport*)a)->count; 
}

void print_report() {
    if (report_count == 0) return;

    qsort(reports, report_count, sizeof(FileReport), compare_reports);

    printf("Updates   File Name\n");
    for (int i = 0; i < report_count; i++) {
        printf("%d %s\n", reports[i].count, reports[i].file_name);
    }

    for (int i = 0; i < report_count; i++) {
        free(reports[i].file_name);
    }
    free(reports);
}
