#include "shell.h"

/**
 * builtin_env - prints the current environment
 * @shell: the state of the shell (unused)
 * @args: the words of the command line (unused)
 *
 * Return: always 0
 */
int builtin_env(shell_t *shell, char **args)
{
	int i;

	(void)shell;
	(void)args;
	for (i = 0; environ[i] != NULL; i++)
		printf("%s\n", environ[i]);
	return (0);
}

/**
 * builtin_setenv - adds an environment variable or changes its value
 * @shell: the state of the shell
 * @args: the words of the command line
 *
 * Return: 0 on success, 1 on failure
 */
int builtin_setenv(shell_t *shell, char **args)
{
	if (args[1] == NULL || args[2] == NULL || args[3] != NULL)
	{
		print_error(shell, "setenv", "Usage: setenv VARIABLE VALUE");
		return (1);
	}
	if (args[1][0] == '\0' || strchr(args[1], '=') != NULL)
	{
		print_error(shell, "setenv", "Invalid variable name");
		return (1);
	}
	if (set_env(args[1], args[2]) == -1)
	{
		print_error(shell, "setenv", "Out of memory");
		return (1);
	}
	return (0);
}

/**
 * builtin_unsetenv - removes an environment variable
 * @shell: the state of the shell
 * @args: the words of the command line
 *
 * Return: 0 on success, 1 on failure
 */
int builtin_unsetenv(shell_t *shell, char **args)
{
	int i;

	if (args[1] == NULL || args[2] != NULL)
	{
		print_error(shell, "unsetenv", "Usage: unsetenv VARIABLE");
		return (1);
	}
	if (args[1][0] == '\0' || strchr(args[1], '=') != NULL)
	{
		print_error(shell, "unsetenv", "Invalid variable name");
		return (1);
	}

	i = find_env(args[1]);
	free(environ[i]);
	for (; environ[i] != NULL; i++)
		environ[i] = environ[i + 1];
	return (0);
}

/**
 * builtin_cd - changes the current directory
 * @shell: the state of the shell
 * @args: the words of the command line, args[1] is the directory
 *
 * Return: 0 on success, 2 on failure
 */
int builtin_cd(shell_t *shell, char **args)
{
	char old[PATH_MAX], new[PATH_MAX];
	char *dir = args[1];
	int go_back = (dir != NULL && strcmp(dir, "-") == 0);

	if (dir == NULL)
		dir = get_env("HOME");
	else if (go_back)
		dir = get_env("OLDPWD");

	/* like sh, stay here if HOME or OLDPWD is not set */
	if (dir == NULL || dir[0] == '\0')
		dir = ".";

	if (getcwd(old, PATH_MAX) == NULL)
		old[0] = '\0';
	if (chdir(dir) == -1)
	{
		fprintf(stderr, "%s: %d: cd: can't cd to %s\n",
			shell->name, shell->count, dir);
		return (2);
	}

	if (getcwd(new, PATH_MAX) == NULL)
		return (2);
	set_env("OLDPWD", old);
	set_env("PWD", new);
	if (go_back)
		printf("%s\n", new);
	return (0);
}
