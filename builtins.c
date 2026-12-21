#include "shell.h"

/**
 * get_builtins - gives the list of the built-in commands
 *
 * Return: the list, the last one has a NULL name
 */
builtin_t *get_builtins(void)
{
	static builtin_t builtins[] = {
		{"alias", builtin_alias, "alias [name[='value'] ...]",
		 "Defines or prints aliases."},
		{"cd", builtin_cd, "cd [DIRECTORY]",
		 "Changes the directory, to $HOME by default or back with -."},
		{"env", builtin_env, "env", "Prints the environment."},
		{"exit", builtin_exit, "exit [STATUS]",
		 "Exits the shell. The default is the last status."},
		{"help", builtin_help, "help [BUILTIN]",
		 "Prints information about built-in commands."},
		{"history", builtin_history, "history",
		 "Prints the command lines, with their numbers."},
		{"setenv", builtin_setenv, "setenv VARIABLE VALUE",
		 "Adds an environment variable or changes its value."},
		{"unsetenv", builtin_unsetenv, "unsetenv VARIABLE",
		 "Removes an environment variable."},
		{NULL, NULL, NULL, NULL}
	};

	return (builtins);
}

/**
 * find_builtin - finds the built-in to run
 * @args: the words of the command line
 *
 * Return: the built-in, or NULL if the command is not one
 */
builtin_t *find_builtin(char **args)
{
	builtin_t *builtin = get_builtins();

	/* env with arguments is the program /usr/bin/env */
	if (_strcmp(args[0], "env") == 0 && args[1] != NULL)
		return (NULL);

	for (; builtin->name != NULL; builtin++)
	{
		if (_strcmp(args[0], builtin->name) == 0)
			return (builtin);
	}
	return (NULL);
}

/**
 * builtin_exit - exits the shell
 * @shell: the state of the shell
 * @args: the words of the command line, args[1] is the status
 *
 * Return: the exit status
 */
int builtin_exit(shell_t *shell, char **args)
{
	int i, digit, number = 0;

	if (args[1] == NULL)
	{
		shell->running = 0;
		return (shell->status);
	}

	for (i = 0; args[1][i] != '\0'; i++)
	{
		digit = args[1][i] - '0';
		if (digit < 0 || digit > 9 || number > (INT_MAX - digit) / 10)
			break;
		number = number * 10 + digit;
	}

	if (i == 0 || args[1][i] != '\0')
	{
		fprintf(stderr, "%s: %d: exit: Illegal number: %s\n",
			shell->name, shell->count, args[1]);
		/* like sh, only a terminal can continue after this error */
		shell->running = shell->interactive;
		return (2);
	}

	shell->running = 0;
	return (number % 256);
}

/**
 * builtin_help - prints information about the built-ins
 * @shell: the state of the shell
 * @args: the words of the command line, args[1] is a built-in
 *
 * Return: 0 on success, 1 if the built-in does not exist
 */
int builtin_help(shell_t *shell, char **args)
{
	builtin_t *builtin = get_builtins();

	if (args[1] == NULL)
	{
		printf("Built-in commands, type help NAME to know more:\n");
		for (; builtin->name != NULL; builtin++)
			printf("  %s\n", builtin->usage);
		return (0);
	}

	for (; builtin->name != NULL; builtin++)
	{
		if (_strcmp(args[1], builtin->name) == 0)
		{
			printf("%s: %s\n    %s\n", builtin->name,
			       builtin->usage, builtin->about);
			return (0);
		}
	}

	fprintf(stderr, "%s: %d: help: no help topics match %s\n",
		shell->name, shell->count, args[1]);
	return (1);
}
