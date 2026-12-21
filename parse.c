#include "shell.h"

/**
 * split_line - splits a command line into words
 * @line: the line to split (it is modified)
 *
 * Return: NULL-terminated array of words, or NULL if malloc fails
 */
char **split_line(char *line)
{
	char **args;
	char *word;
	int i = 0;

	/* n characters hold at most n / 2 + 1 words, plus the final NULL */
	args = malloc(sizeof(char *) * (strlen(line) / 2 + 2));
	if (args == NULL)
		return (NULL);

	word = strtok(line, DELIMS);
	while (word != NULL)
	{
		args[i] = word;
		i++;
		word = strtok(NULL, DELIMS);
	}
	args[i] = NULL;

	return (args);
}
