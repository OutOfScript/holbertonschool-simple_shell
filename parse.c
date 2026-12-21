#include "shell.h"

/**
 * split_line - splits an expanded line into words, without strtok
 * @line: the line made by expand_line (it is modified)
 *
 * Return: NULL-terminated array of words, or NULL if malloc fails
 */
char **split_line(char *line)
{
	char **args, *end = line;
	int i, words = 0, in_word = 0;

	/* n characters hold at most n / 2 + 1 words, plus the final NULL */
	args = malloc(sizeof(char *) * (_strlen(line) / 2 + 2));
	if (args == NULL)
		return (NULL);

	for (i = 0; line[i] != '\0'; i++)
	{
		if (line[i] == WORD_END)
		{
			if (in_word)
			{
				*end = '\0';
				end++;
			}
			in_word = 0;
			continue;
		}
		if (!in_word)
		{
			args[words] = end;
			words++;
			in_word = 1;
		}
		/* the mark starts a word (even an empty one), but is not kept */
		if (line[i] != QUOTE_MARK)
		{
			*end = line[i];
			end++;
		}
	}
	*end = '\0';
	args[words] = NULL;

	return (args);
}
