#include "shell.h"

/**
 * find_alias - finds an alias
 * @shell: the state of the shell
 * @name: the name, it does not have to end after len characters
 * @len: the length of the name
 *
 * Return: the alias, or NULL if it does not exist
 */
alias_t *find_alias(shell_t *shell, char *name, size_t len)
{
	alias_t *alias;

	for (alias = shell->aliases; alias != NULL; alias = alias->next)
	{
		if (_strlen(alias->name) == len &&
		    _strncmp(alias->name, name, len) == 0)
			break;
	}
	return (alias);
}

/**
 * set_alias - defines an alias or changes its value
 * @shell: the state of the shell
 * @text: the definition, name=value
 * @len: the length of the name
 *
 * Return: 0 on success, 1 if malloc fails
 */
int set_alias(shell_t *shell, char *text, size_t len)
{
	alias_t *alias = find_alias(shell, text, len), **last;
	char *value = _strdup(text + len + 1);

	if (value == NULL)
		return (1);
	if (alias != NULL)
	{
		free(alias->value);
		alias->value = value;
		return (0);
	}

	alias = malloc(sizeof(alias_t));
	if (alias != NULL)
		alias->name = malloc(len + 1);
	if (alias == NULL || alias->name == NULL)
	{
		free(alias);
		free(value);
		return (1);
	}
	copy_chars(alias->name, text, len);
	alias->name[len] = '\0';
	alias->value = value;
	alias->used = 0;
	alias->next = NULL;

	/* add it at the end, to print the aliases in order */
	last = &shell->aliases;
	while (*last != NULL)
		last = &(*last)->next;
	*last = alias;
	return (0);
}

/**
 * builtin_alias - defines or prints aliases
 * @shell: the state of the shell
 * @args: the words of the command line
 *
 * Return: 0 on success, 1 if an alias does not exist
 */
int builtin_alias(shell_t *shell, char **args)
{
	alias_t *alias;
	size_t len;
	int i, status = 0;

	if (args[1] == NULL)
	{
		for (alias = shell->aliases; alias != NULL; alias = alias->next)
			printf("%s='%s'\n", alias->name, alias->value);
	}

	for (i = 1; args[i] != NULL; i++)
	{
		len = count_until(args[i], "=");
		if (len > 0 && args[i][len] == '=')
		{
			status |= set_alias(shell, args[i], len);
			continue;
		}

		alias = find_alias(shell, args[i], _strlen(args[i]));
		if (alias != NULL)
			printf("%s='%s'\n", alias->name, alias->value);
		else
		{
			fprintf(stderr, "alias: %s not found\n", args[i]);
			status = 1;
		}
	}
	return (status);
}

/**
 * free_aliases - frees all the aliases
 * @shell: the state of the shell
 */
void free_aliases(shell_t *shell)
{
	alias_t *next;

	while (shell->aliases != NULL)
	{
		next = shell->aliases->next;
		free(shell->aliases->name);
		free(shell->aliases->value);
		free(shell->aliases);
		shell->aliases = next;
	}
}
