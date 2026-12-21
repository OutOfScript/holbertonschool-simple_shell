#include "shell.h"

/**
 * history_path - builds the path of the history file
 *
 * Return: the path (must be freed), or NULL if HOME is not set
 */
char *history_path(void)
{
	char *home = get_env("HOME");
	char *path;

	if (home == NULL)
		return (NULL);

	path = malloc(_strlen(home) + _strlen(HISTORY_FILE) + 2);
	if (path != NULL)
		sprintf(path, "%s/%s", home, HISTORY_FILE);
	return (path);
}

/**
 * load_history - counts the lines of the history file
 * @shell: the state of the shell, history_start is updated
 */
void load_history(shell_t *shell)
{
	char buffer[READ_SIZE], *path = history_path();
	ssize_t i, len;
	int fd, lines = 0;

	if (path == NULL)
		return;
	fd = open(path, O_RDONLY);
	free(path);
	if (fd == -1)
		return;

	while ((len = read(fd, buffer, READ_SIZE)) > 0)
	{
		for (i = 0; i < len; i++)
		{
			if (buffer[i] == '\n')
				lines++;
		}
	}
	close(fd);
	shell->history_start = lines % HISTORY_MAX;
}

/**
 * add_history - adds a line at the end of the history
 * @shell: the state of the shell
 * @line: the command line, empty lines are not added
 */
void add_history(shell_t *shell, char *line)
{
	history_t *new;

	if (line[count_in(line, BLANKS)] == '\0')
		return;

	new = malloc(sizeof(history_t));
	if (new == NULL)
		return;
	new->next = NULL;
	new->line = _strdup(line);
	if (new->line == NULL)
	{
		free(new);
		return;
	}
	new->line[count_until(new->line, "\n")] = '\0';

	if (shell->history == NULL)
		shell->history = new;
	else
		shell->history_end->next = new;
	shell->history_end = new;
}

/**
 * builtin_history - prints the history with line numbers
 * @shell: the state of the shell
 * @args: the words of the command line (unused)
 *
 * Return: always 0
 */
int builtin_history(shell_t *shell, char **args)
{
	history_t *node;
	int number = shell->history_start;

	(void)args;
	for (node = shell->history; node != NULL; node = node->next)
	{
		printf("%d %s\n", number, node->line);
		number++;
	}
	return (0);
}

/**
 * save_history - adds the history to the history file and frees it
 * @shell: the state of the shell
 */
void save_history(shell_t *shell)
{
	char *path = history_path();
	history_t *next;
	int fd = -1;

	/* the old lines are already in the file, so only add the new ones */
	if (path != NULL && shell->history != NULL)
		fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0600);
	free(path);

	while (shell->history != NULL)
	{
		next = shell->history->next;
		if (fd != -1)
		{
			write(fd, shell->history->line,
			      _strlen(shell->history->line));
			write(fd, "\n", 1);
		}
		free(shell->history->line);
		free(shell->history);
		shell->history = next;
	}

	if (fd != -1)
		close(fd);
}
