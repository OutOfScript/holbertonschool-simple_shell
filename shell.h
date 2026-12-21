#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define PROMPT "($) "
#define DELIMS " \t\n"

extern char **environ;

/* parse.c */
char **split_line(char *line);

/* path.c */
char *get_path(void);
char *search_path(char *command);
char *find_command(char *command);

/* builtins.c */
int is_exit(char **args);
int is_env(char **args);
void print_env(void);

/* execute.c */
void print_error(char *name, int count, char *command, char *message);
int run_program(char *path, char **args);
int execute(char **args, char *name, int count);

#endif /* SHELL_H */
