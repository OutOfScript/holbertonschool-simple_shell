#include "shell.h"

/**
 * handle_sigint - shows a new prompt when Ctrl+C is pressed
 * @sig: the signal number (unused)
 */
void handle_sigint(int sig)
{
	(void)sig;
	write(STDOUT_FILENO, "\n" PROMPT, _strlen(PROMPT) + 1);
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
 * open_input - opens the file that contains the commands
 * @argc: number of arguments
 * @argv: the arguments, argv[1] is the file
 *
 * Return: the file descriptor to read from, or -1 on failure
 */
int open_input(int argc, char **argv)
{
	int fd;

	if (argc < 2)
		return (STDIN_FILENO);

	/* the programs run by the shell must not get this descriptor */
	fd = open(argv[1], O_RDONLY | O_CLOEXEC);
	if (fd == -1)
		fprintf(stderr, "%s: 0: Can't open %s\n", argv[0], argv[1]);
	return (fd);
}

/**
 * run_shell - reads and runs the lines until the end
 * @shell: the state of the shell
 * @fd: the file descriptor to read from
 */
void run_shell(shell_t *shell, int fd)
{
	char *line = NULL;
	size_t size = 0;

	while (shell->running)
	{
		if (shell->interactive)
		{
			signal(SIGINT, handle_sigint);
			write(STDOUT_FILENO, PROMPT, _strlen(PROMPT));
		}

		if (read_line(&line, &size, fd) == -1)
		{
			if (shell->interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		/* while a program runs, Ctrl+C must only stop that program */
		if (shell->interactive)
			signal(SIGINT, handle_running);
		shell->count++;
		add_history(shell, line);
		run_text(shell, line);
	}
	free(line);
}

/**
 * main - simple UNIX command line interpreter
 * @argc: number of arguments
 * @argv: the arguments, argv[0] is used in error messages
 *
 * Return: the status of the last command
 */
int main(int argc, char **argv)
{
	shell_t shell;
	int fd = open_input(argc, argv);

	if (fd == -1)
		return (127);
	if (copy_env() == -1)
		return (1);

	shell.name = argv[0];
	shell.count = 0;
	shell.status = 0;
	shell.aliases = NULL;
	shell.history = NULL;
	shell.history_end = NULL;
	shell.history_start = 0;
	shell.running = 1;
	shell.interactive = isatty(fd);

	load_history(&shell);
	run_shell(&shell, fd);
	save_history(&shell);

	free_aliases(&shell);
	free_env();
	if (fd != STDIN_FILENO)
		close(fd);
	return (shell.status);
}
