#include "shell.h"

/**
 * find_operator - finds the next ; && or || that is not inside quotes
 * @text: the text to search
 *
 * Return: the address of the operator, or of the final '\0'
 */
char *find_operator(char *text)
{
	char quote = '\0';

	for (; *text != '\0'; text++)
	{
		if (quote != '\0')
		{
			if (*text == quote)
				quote = '\0';
		}
		else if (*text == '\'' || *text == '"')
			quote = *text;
		else if (*text == ';')
			break;
		else if ((*text == '&' || *text == '|') && text[1] == *text)
			break;
	}
	return (text);
}

/**
 * remove_comment - cuts the text at the first # that starts a word
 * @text: the text to cut
 */
void remove_comment(char *text)
{
	char quote = '\0';
	int i;

	for (i = 0; text[i] != '\0'; i++)
	{
		if (quote != '\0')
		{
			if (text[i] == quote)
				quote = '\0';
		}
		else if (text[i] == '\'' || text[i] == '"')
			quote = text[i];
		else if (text[i] == '#' &&
			 (i == 0 || is_in(text[i - 1], BLANKS ";&|")))
		{
			text[i] = '\0';
			break;
		}
	}
}

/**
 * syntax_error - prints a syntax error the same way sh does
 * @shell: the state of the shell
 * @text: the operator that is not in the right place
 * @len: the length of the operator, 0 for the end of the line
 *
 * Return: always 0
 */
int syntax_error(shell_t *shell, char *text, int len)
{
	if (len == 0)
		fprintf(stderr, "%s: %d: Syntax error: end of file unexpected\n",
			shell->name, shell->count);
	else
		fprintf(stderr, "%s: %d: Syntax error: \"%.*s\" unexpected\n",
			shell->name, shell->count, len, text);

	shell->status = 2;
	if (!shell->interactive)
		shell->running = 0;
	return (0);
}

/**
 * check_syntax - checks that there is a command around every operator
 * @shell: the state of the shell
 * @text: the text to check
 *
 * Return: 1 if the syntax is correct, 0 otherwise
 */
int check_syntax(shell_t *shell, char *text)
{
	char *operator, last = ';';
	int len;

	while (1)
	{
		operator = find_operator(text);
		text += count_in(text, BLANKS);

		if (*operator == '\0')
		{
			/* a command is needed after && and ||, but not after ; */
			if (*text == '\0' && last != ';')
				return (syntax_error(shell, text, 0));
			return (1);
		}

		/* && and || have two characters, and ;; is always an error */
		len = (operator[1] == operator[0]) ? 2 : 1;
		if (text == operator || (*operator == ';' && len == 2))
			return (syntax_error(shell, operator, len));

		last = *operator;
		text = operator + len;
	}
}
