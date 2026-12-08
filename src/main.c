#include "repl.h"

int main(int argc, char *argv[]) {
    if (argc > 1) {
        int status = execute_command(argc - 1, argv + 1);

        return status == CMD_ERROR ? 1 : 0;
    }

    run_repl();

    return 0;
}