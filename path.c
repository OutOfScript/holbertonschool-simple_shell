#include "shell.h"

/**
 * search_path - looks for a command in every directory of PATH
 * @command: the command name
 *
 * Return: the full path (must be freed), or NULL if not found
 */
char *search_path(char *command)
{
	char *dir = get_env("PATH");
	char *full;
	struct stat st;
	int len;

	while (dir != NULL)
	{
		len = strcspn(dir, ":");
		full = malloc(len + strlen(command) + 3);
		if (full == NULL)
			return (NULL);

		/* an empty directory in PATH means the current one */
		if (len == 0)
			sprintf(full, "./%s", command);
		else
			sprintf(full, "%.*s/%s", len, dir, command);

		if (stat(full, &st) == 0 && S_ISREG(st.st_mode) &&
		    access(full, X_OK) == 0)
			return (full);
		free(full);

		dir = strchr(dir, ':');
		if (dir != NULL)
			dir++;
	}
	return (NULL);
}

/**
 * find_command - gets the path of the program to run
 * @command: the first word of the command line
 *
 * Return: the path (must be freed), or NULL if it does not exist
 */
char *find_command(char *command)
{
	struct stat st;

	if (strchr(command, '/') == NULL)
		return (search_path(command));

	if (stat(command, &st) == 0)
		return (strdup(command));

	return (NULL);
}
