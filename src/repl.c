#include "repl.h"
#include "calculator.h"
#include "parser.h"

#include <stdio.h>
#include <string.h>
#include <math.h>

int execute_command(int argc, char *argv[]) {
    if (argc == 0) {
        return CMD_SUCCESS;
    }

    char *cmd = argv[0];

    if (strcmp(cmd, "exit") == 0 && argc == 1) {
        return CMD_EXIT;
    }

    if (strcmp(cmd, "help") == 0 && argc == 1) {
        printf("Available commands:\n");
        printf("  add <a> <b>\n");
        printf("  sub <a> <b>\n");
        printf("  mul <a> <b>\n");
        printf("  div <a> <b>\n");
        printf("  sqrt <n>\n");
        printf("  pow <base> <exponent>\n");
        printf("  mod <a> <b>\n");
        printf("  gcd <a> <b> ...\n");
        printf("  anagram <word1> <word2>\n");
        printf("  help\n");
        printf("  exit\n");

        return CMD_SUCCESS;
    }

    if (strcmp(cmd, "anagram") == 0 && argc == 3) {
        printf("%s\n", is_anagram(argv[1], argv[2])
               ? "true" : "false");

        return CMD_SUCCESS;
    }

    if (strcmp(cmd, "gcd") == 0 && argc >= 3
        && argc <= MAX_ARGS) {

        long numbers[MAX_ARGS];

        for (int i = 1; i < argc; i++) {
            if (!parse_long(argv[i], &numbers[i - 1])
                || numbers[i - 1] < 0) {
                fprintf(stderr,
                        "Error: Expected nonnegative integers.\n");
                return CMD_ERROR;
            }
        }

        printf("%ld\n", gcd_many(numbers, argc - 1));
        return CMD_SUCCESS;
    }

    if (strcmp(cmd, "mod") == 0 && argc == 3) {
        long a, b;

        if (!parse_long(argv[1], &a)
            || !parse_long(argv[2], &b)
            || b == 0) {
            fprintf(stderr, "Error: Invalid modulo operands.\n");
            return CMD_ERROR;
        }

        printf("%ld\n", modulo(a, b));
        return CMD_SUCCESS;
    }

    if (strcmp(cmd, "sqrt") == 0 && argc == 2) {
        double n;

        if (!parse_double(argv[1], &n) || n < 0) {
            fprintf(stderr, "Error: Invalid square root operand.\n");
            return CMD_ERROR;
        }

        printf("%.10g\n", square_root(n));
        return CMD_SUCCESS;
    }

    if (argc == 3) {
        double a, b, result;

        if (!parse_double(argv[1], &a)
            || !parse_double(argv[2], &b)) {
            fprintf(stderr, "Error: Invalid numeric input.\n");
            return CMD_ERROR;
        }

        if (strcmp(cmd, "add") == 0) {
            result = add(a, b);
        } else if (strcmp(cmd, "sub") == 0) {
            result = subtract(a, b);
        } else if (strcmp(cmd, "mul") == 0) {
            result = multiply(a, b);
        } else if (strcmp(cmd, "div") == 0) {
            if (b == 0) {
                fprintf(stderr, "Error: Division by zero.\n");
                return CMD_ERROR;
            }

            result = divide(a, b);
        } else if (strcmp(cmd, "pow") == 0) {
            result = power(a, b);
        } else {
            fprintf(stderr, "Error: Unknown command.\n");
            return CMD_ERROR;
        }

        if (!isfinite(result)) {
            fprintf(stderr,
                    "Error: Result outside valid numeric range.\n");
            return CMD_ERROR;
        }

        printf("%.10g\n", result);
        return CMD_SUCCESS;
    }

    fprintf(stderr,
            "Error: Invalid command or arguments. Type 'help'.\n");
    return CMD_ERROR;
}

void run_repl(void) {
    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    printf("MiniCalc v1.0\n");
    printf("Type 'help' for available commands.\n");

    while (1) {
        printf("> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            int c = getchar();

            if (c != '\n' && c != EOF) {
                while ((c = getchar()) != '\n' && c != EOF) {
                    // Discard remaining input
                }

                fprintf(stderr, "Error: Input too long.\n");
                continue;
            }
        }

        int argc = tokenize(input, args, MAX_ARGS);

        if (argc < 0) {
            fprintf(stderr, "Error: Too many arguments.\n");
            continue;
        }

        if (execute_command(argc, args) == CMD_EXIT) {
            break;
        }
    }

    printf("Goodbye!\n");
}
