#include "shell.h"

/**
 * run_alias - if the first word is an alias, runs its value instead
 * @shell: the state of the shell
 * @text: the command
 *
 * Return: 1 if an alias was replaced, 0 otherwise
 */
int run_alias(shell_t *shell, char *text)
{
	alias_t *alias;
	char *new;
	size_t len;

	text += count_in(text, BLANKS);
	len = count_until(text, BLANKS);
	alias = find_alias(shell, text, len);
	if (alias == NULL || alias->used)
		return (0);

	new = malloc(_strlen(alias->value) + _strlen(text + len) + 1);
	if (new == NULL)
		return (0);
	sprintf(new, "%s%s", alias->value, text + len);

	/* ls='ls -l' must not replace ls again and again */
	alias->used = 1;
	run_text(shell, new);
	alias->used = 0;

	free(new);
	return (1);
}

/**
 * run_command - runs one command, without operators
 * @shell: the state of the shell
 * @text: the command
 */
void run_command(shell_t *shell, char *text)
{
	builtin_t *builtin;
	char *expanded, **args;

	if (run_alias(shell, text))
		return;

	expanded = expand_line(shell, text);
	if (expanded == NULL)
		return;
	args = split_line(expanded);
	if (args == NULL)
	{
		free(expanded);
		return;
	}

	if (args[0] != NULL)
	{
		builtin = find_builtin(args);
		if (builtin != NULL)
		{
			shell->status = builtin->run(shell, args);
			fflush(stdout);
		}
		else
			shell->status = execute(shell, args);
	}

	free(args);
	free(expanded);
}

/**
 * run_text - runs commands separated by ; && and ||
 * @shell: the state of the shell
 * @text: the commands (the text is modified)
 */
void run_text(shell_t *shell, char *text)
{
	char *operator, type, last = ';';

	remove_comment(text);
	if (!check_syntax(shell, text))
		return;

	while (shell->running)
	{
		operator = find_operator(text);
		type = *operator;
		*operator = '\0';

		if (last == ';' || (last == '&' && shell->status == 0) ||
		    (last == '|' && shell->status != 0))
			run_command(shell, text);

		if (type == '\0')
			break;
		last = type;
		text = operator + (type == ';' ? 1 : 2);
	}
}
