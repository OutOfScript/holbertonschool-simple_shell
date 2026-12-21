#include "shell.h"

/**
 * is_name_char - checks if a character can be in the name of a variable
 * @c: the character
 *
 * Return: 1 if it can, 0 otherwise
 */
int is_name_char(char c)
{
	return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
		(c >= '0' && c <= '9') || c == '_');
}

/**
 * add_char - adds a character at the end of a buffer
 * @buffer: the buffer, its data becomes NULL if malloc fails
 * @c: the character
 */
void add_char(buffer_t *buffer, char c)
{
	char *new;

	if (buffer->data == NULL)
		return;

	if (buffer->len == buffer->size)
	{
		new = resize(buffer->data, buffer->len, buffer->size * 2);
		if (new == NULL)
			free(buffer->data);
		buffer->data = new;
		buffer->size *= 2;
		if (new == NULL)
			return;
	}
	buffer->data[buffer->len] = c;
	buffer->len++;
}

/**
 * add_value - adds the value of a variable at the end of a buffer
 * @buffer: the buffer
 * @value: the value, or NULL if the variable does not exist
 * @quote: the quote around the variable, or '\0'
 */
void add_value(buffer_t *buffer, char *value, char quote)
{
	int i;

	for (i = 0; value != NULL && value[i] != '\0'; i++)
	{
		if (quote == '\0' && strchr(BLANKS, value[i]) != NULL)
			add_char(buffer, WORD_END);
		else
			add_char(buffer, value[i]);
	}
}

/**
 * add_variable - replaces a variable: $?, $$ or $NAME
 * @shell: the state of the shell
 * @buffer: the buffer where the value is added
 * @text: the text after the $
 * @quote: the quote around the variable, or '\0'
 *
 * Return: the number of characters used after the $
 */
int add_variable(shell_t *shell, buffer_t *buffer, char *text, char quote)
{
	char number[20], *name;
	size_t len = 0;

	if (text[0] == '?' || text[0] == '$')
	{
		sprintf(number, "%d",
			text[0] == '?' ? shell->status : (int)getpid());
		add_value(buffer, number, quote);
		return (1);
	}

	while (is_name_char(text[len]))
		len++;
	if (len == 0)
	{
		add_char(buffer, '$');
		return (0);
	}

	name = malloc(len + 1);
	if (name == NULL)
		return (len);
	memcpy(name, text, len);
	name[len] = '\0';
	add_value(buffer, get_env(name), quote);
	free(name);
	return (len);
}

/**
 * expand_line - replaces the variables and removes the quotes
 * @shell: the state of the shell
 * @text: the command
 *
 * Return: a new string where the words end with WORD_END, or NULL
 */
char *expand_line(shell_t *shell, char *text)
{
	buffer_t buffer;
	char quote = '\0';
	int i;

	buffer.len = 0;
	buffer.size = READ_SIZE;
	buffer.data = malloc(buffer.size);

	for (i = 0; text[i] != '\0'; i++)
	{
		if (quote != '\0' && text[i] == quote)
			quote = '\0';
		else if (quote == '\0' && (text[i] == '\'' || text[i] == '"'))
		{
			quote = text[i];
			add_char(&buffer, QUOTE_MARK);
		}
		else if (text[i] == '$' && quote != '\'')
			i += add_variable(shell, &buffer, text + i + 1, quote);
		else if (quote == '\0' && strchr(BLANKS, text[i]) != NULL)
			add_char(&buffer, WORD_END);
		else
			add_char(&buffer, text[i]);
	}
	add_char(&buffer, '\0');
	return (buffer.data);
}
