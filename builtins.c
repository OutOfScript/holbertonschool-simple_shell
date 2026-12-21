#include "shell.h"

/**
 * is_exit - checks if the command is the exit built-in
 * @args: the words of the command line
 *
 * Return: 1 if it is, 0 otherwise
 */
int is_exit(char **args)
{
	return (strcmp(args[0], "exit") == 0);
}

/**
 * is_env - checks if the command is the env built-in
 * @args: the words of the command line
 *
 * Return: 1 if it is env without arguments, 0 otherwise
 */
int is_env(char **args)
{
	return (strcmp(args[0], "env") == 0 && args[1] == NULL);
}

/**
 * print_env - prints the current environment
 */
void print_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
		printf("%s\n", environ[i]);
	fflush(stdout);
}
