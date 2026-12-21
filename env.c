#include "shell.h"

/**
 * find_env - finds a variable in the environment
 * @name: the name of the variable
 *
 * Return: its index, or the number of variables if it does not exist
 */
int find_env(char *name)
{
	size_t len = _strlen(name);
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (_strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			break;
	}
	return (i);
}

/**
 * get_env - gets the value of a variable
 * @name: the name of the variable
 *
 * Return: the value, or NULL if it does not exist
 */
char *get_env(char *name)
{
	char *variable = environ[find_env(name)];

	if (variable == NULL)
		return (NULL);
	return (variable + _strlen(name) + 1);
}

/**
 * set_env - adds a variable or changes its value
 * @name: the name of the variable
 * @value: the new value
 *
 * Return: 0 on success, -1 if malloc fails
 */
int set_env(char *name, char *value)
{
	int i = find_env(name);
	char *variable, **new;

	variable = malloc(_strlen(name) + _strlen(value) + 2);
	if (variable == NULL)
		return (-1);
	sprintf(variable, "%s=%s", name, value);

	if (environ[i] == NULL)
	{
		new = resize(environ, sizeof(char *) * i,
			     sizeof(char *) * (i + 2));
		if (new == NULL)
		{
			free(variable);
			return (-1);
		}
		environ = new;
		environ[i + 1] = NULL;
	}
	else
		free(environ[i]);

	environ[i] = variable;
	return (0);
}

/**
 * copy_env - replaces environ with a copy that can be changed and freed
 *
 * Return: 0 on success, -1 if malloc fails
 */
int copy_env(void)
{
	char **copy;
	int i, count = 0;

	while (environ[count] != NULL)
		count++;

	copy = malloc(sizeof(char *) * (count + 1));
	if (copy == NULL)
		return (-1);

	for (i = 0; i < count; i++)
	{
		copy[i] = _strdup(environ[i]);
		if (copy[i] == NULL)
		{
			while (i > 0)
				free(copy[--i]);
			free(copy);
			return (-1);
		}
	}
	copy[count] = NULL;
	environ = copy;
	return (0);
}

/**
 * free_env - frees the copy made by copy_env
 */
void free_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
		free(environ[i]);
	free(environ);
	environ = NULL;
}
