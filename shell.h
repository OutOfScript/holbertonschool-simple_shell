#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define PROMPT "($) "
#define BLANKS " \t\n"
#define READ_SIZE 1024
#define HISTORY_FILE ".simple_shell_history"
#define HISTORY_MAX 4096

/* marks used between expand_line and split_line */
#define WORD_END '\1'
#define QUOTE_MARK '\2'

extern char **environ;

/**
 * struct alias_s - an alias, in a linked list
 * @name: the name of the alias
 * @value: the text that replaces the name
 * @used: 1 while the alias is being replaced, to avoid endless loops
 * @next: the next alias
 */
typedef struct alias_s
{
	char *name;
	char *value;
	int used;
	struct alias_s *next;
} alias_t;

/**
 * struct history_s - a line of the history, in a linked list
 * @line: the command line
 * @next: the next line
 */
typedef struct history_s
{
	char *line;
	struct history_s *next;
} history_t;

/**
 * struct shell_s - the state of the shell
 * @name: the name of the shell (argv[0])
 * @count: the number of the current line
 * @status: the status of the last command
 * @running: 0 when the shell must stop
 * @interactive: 1 if the commands are typed in a terminal
 * @aliases: the list of aliases
 * @history: the first line of the history
 * @history_end: the last line of the history
 * @history_start: the number of the first line of the history
 */
typedef struct shell_s
{
	char *name;
	int count;
	int status;
	int running;
	int interactive;
	alias_t *aliases;
	history_t *history;
	history_t *history_end;
	int history_start;
} shell_t;

/**
 * struct builtin_s - a built-in command
 * @name: the name of the command
 * @run: the function that runs it, it returns the status
 * @usage: how to use it
 * @about: what it does
 */
typedef struct builtin_s
{
	char *name;
	int (*run)(shell_t *shell, char **args);
	char *usage;
	char *about;
} builtin_t;

/**
 * struct buffer_s - a string that grows when needed
 * @data: the characters
 * @len: the number of characters
 * @size: the allocated size
 */
typedef struct buffer_s
{
	char *data;
	size_t len;
	size_t size;
} buffer_t;

/* strings.c */
size_t _strlen(char *s);
int _strcmp(char *a, char *b);
int _strncmp(char *a, char *b, size_t n);
char *_strdup(char *s);
void copy_chars(char *to, char *from, size_t n);

/* search.c */
int is_in(char c, char *list);
size_t count_in(char *s, char *list);
size_t count_until(char *s, char *list);

/* read_line.c */
void *resize(void *old, size_t old_size, size_t new_size);
ssize_t read_line(char **line, size_t *size, int fd);

/* operators.c */
char *find_operator(char *text);
void remove_comment(char *text);
int syntax_error(shell_t *shell, char *text, int len);
int check_syntax(shell_t *shell, char *text);

/* run.c */
int run_alias(shell_t *shell, char *text);
void run_command(shell_t *shell, char *text);
void run_text(shell_t *shell, char *text);

/* expand.c */
int is_name_char(char c);
void add_char(buffer_t *buffer, char c);
void add_value(buffer_t *buffer, char *value, char quote);
int add_variable(shell_t *shell, buffer_t *buffer, char *text, char quote);
char *expand_line(shell_t *shell, char *text);

/* parse.c */
char **split_line(char *line);

/* env.c */
int find_env(char *name);
char *get_env(char *name);
int set_env(char *name, char *value);
int copy_env(void);
void free_env(void);

/* path.c */
char *search_path(char *command);
char *find_command(char *command);

/* execute.c */
void print_error(shell_t *shell, char *command, char *message);
int run_program(char *path, char **args);
int execute(shell_t *shell, char **args);

/* builtins.c */
builtin_t *get_builtins(void);
builtin_t *find_builtin(char **args);
int builtin_exit(shell_t *shell, char **args);
int builtin_help(shell_t *shell, char **args);

/* builtins_env.c */
int builtin_env(shell_t *shell, char **args);
int builtin_setenv(shell_t *shell, char **args);
int builtin_unsetenv(shell_t *shell, char **args);
int builtin_cd(shell_t *shell, char **args);

/* alias.c */
alias_t *find_alias(shell_t *shell, char *name, size_t len);
int set_alias(shell_t *shell, char *text, size_t len);
int builtin_alias(shell_t *shell, char **args);
void free_aliases(shell_t *shell);

/* history.c */
char *history_path(void);
void load_history(shell_t *shell);
void add_history(shell_t *shell, char *line);
int builtin_history(shell_t *shell, char **args);
void save_history(shell_t *shell);

#endif /* SHELL_H */
