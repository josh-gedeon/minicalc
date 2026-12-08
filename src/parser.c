#include "parser.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>

int parse_double(const char *str, double *result) {
    char *end;

    errno = 0;
    double value = strtod(str, &end);

    if (end == str || *end != '\0' ||
        errno == ERANGE || !isfinite(value)) {
        return 0;
    }

    *result = value;
    return 1;
}

int parse_long(const char *str, long *result) {
    char *end;

    errno = 0;
    long value = strtol(str, &end, 10);

    if (end == str || *end != '\0' ||
        errno == ERANGE) {
        return 0;
    }

    *result = value;
    return 1;
}

int tokenize(char *input, char *args[], int max_args) {
    int count = 0;
    char *token = strtok(input, " \t\r\n");

    while (token != NULL) {
        if (count >= max_args) {
            return -1;
        }

        args[count++] = token;
        token = strtok(NULL, " \t\r\n");
    }

    return count;
}