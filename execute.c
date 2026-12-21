#include "shell.h"

/**
 * print_error - prints an error the same way sh does
 * @name: the name of the shell (argv[0])
 * @count: the number of the current line
 * @command: the command that failed
 * @message: the reason
 */
void print_error(char *name, int count, char *command, char *message)
{
	fprintf(stderr, "%s: %d: %s: %s\n", name, count, command, message);
}

/**
 * run_program - runs a program in a child process and waits for it
 * @path: the path of the program
 * @args: the words of the command line
 *
 * Return: the exit status of the program
 */
int run_program(char *path, char **args)
{
	pid_t pid;
	int status = 0;

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (2);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		perror(path);
		_exit(126);
	}

	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));

	return (WEXITSTATUS(status));
}

/**
 * execute - finds a command and runs it
 * @args: the words of the command line
 * @name: the name of the shell (argv[0])
 * @count: the number of the current line
 *
 * Return: the exit status of the command
 */
int execute(char **args, char *name, int count)
{
	char *path;
	struct stat st;
	int status;

	/* the command is checked first, so fork is only called if it exists */
	path = find_command(args[0]);
	if (path == NULL)
	{
		print_error(name, count, args[0], "not found");
		return (127);
	}

	if (stat(path, &st) == -1 || S_ISDIR(st.st_mode) ||
	    access(path, X_OK) == -1)
	{
		print_error(name, count, args[0], "Permission denied");
		status = 126;
	}
	else
	{
		status = run_program(path, args);
	}

	free(path);
	return (status);
}
