#ifndef REPL_H
#define REPL_H

#define CMD_SUCCESS 0
#define CMD_ERROR 1
#define CMD_EXIT 2

int execute_command(int argc, char *argv[]);
void run_repl(void);

#endif