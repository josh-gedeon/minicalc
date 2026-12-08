#ifndef PARSER_H
#define PARSER_H

#define MAX_INPUT 1024
#define MAX_ARGS 64

int parse_double(const char *str, double *result);
int parse_long(const char *str, long *result);
int tokenize(char *input, char *args[], int max_args);

#endif