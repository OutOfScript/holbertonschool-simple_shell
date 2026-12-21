#include "shell.h"

/**
 * handle_sigint - shows a new prompt when Ctrl+C is pressed
 * @sig: the signal number (unused)
 */
void handle_sigint(int sig)
{
	(void)sig;
	write(STDOUT_FILENO, "\n" PROMPT, strlen(PROMPT) + 1);
}

/**
 * handle_running - moves to a new line when Ctrl+C stops a program
 * @sig: the signal number (unused)
 */
void handle_running(int sig)
{
	(void)sig;
	write(STDOUT_FILENO, "\n", 1);
}

/**
 * process_line - runs one command line
 * @line: the line to run
 * @name: the name of the shell (argv[0])
 * @count: the number of the line
 * @status: the status of the last command, updated here
 *
 * Return: 0 if the shell must stop, 1 otherwise
 */
int process_line(char *line, char *name, int count, int *status)
{
	char **args;
	int keep_going = 1;

	args = split_line(line);
	if (args == NULL)
		return (0);

	if (args[0] != NULL)
	{
		if (is_exit(args))
			keep_going = 0;
		else if (is_env(args))
		{
			print_env();
			*status = 0;
		}
		else
			*status = execute(args, name, count);
	}

	free(args);
	return (keep_going);
}

/**
 * main - simple UNIX command line interpreter
 * @argc: number of arguments (unused)
 * @argv: the arguments, argv[0] is used in error messages
 *
 * Return: the status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	size_t size = 0;
	int count = 0, status = 0, keep_going = 1;
	int interactive = isatty(STDIN_FILENO);

	(void)argc;
	while (keep_going)
	{
		if (interactive)
		{
			signal(SIGINT, handle_sigint);
			write(STDOUT_FILENO, PROMPT, strlen(PROMPT));
		}

		if (getline(&line, &size, stdin) == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		/* while a program runs, Ctrl+C must only stop that program */
		if (interactive)
			signal(SIGINT, handle_running);
		count++;
		keep_going = process_line(line, argv[0], count, &status);
	}

	free(line);
	return (status);
}
