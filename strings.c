#include "shell.h"

/**
 * _strlen - counts the characters of a string
 * @s: the string
 *
 * Return: the number of characters
 */
size_t _strlen(char *s)
{
	size_t len = 0;

	while (s[len] != '\0')
		len++;
	return (len);
}

/**
 * _strcmp - compares two strings
 * @a: the first string
 * @b: the second string
 *
 * Return: 0 if they are equal, another number otherwise
 */
int _strcmp(char *a, char *b)
{
	while (*a != '\0' && *a == *b)
	{
		a++;
		b++;
	}
	return (*a - *b);
}

/**
 * _strncmp - compares the first characters of two strings
 * @a: the first string
 * @b: the second string
 * @n: the number of characters to compare
 *
 * Return: 0 if they are equal, another number otherwise
 */
int _strncmp(char *a, char *b, size_t n)
{
	size_t i;

	for (i = 0; i < n; i++)
	{
		if (a[i] != b[i] || a[i] == '\0')
			return (a[i] - b[i]);
	}
	return (0);
}

/**
 * _strdup - copies a string into new memory
 * @s: the string
 *
 * Return: the copy (must be freed), or NULL if malloc fails
 */
char *_strdup(char *s)
{
	size_t len = _strlen(s) + 1;
	char *copy = malloc(len);

	if (copy != NULL)
		copy_chars(copy, s, len);
	return (copy);
}

/**
 * copy_chars - copies characters
 * @to: where to copy
 * @from: the characters to copy
 * @n: the number of characters
 */
void copy_chars(char *to, char *from, size_t n)
{
	size_t i;

	for (i = 0; i < n; i++)
		to[i] = from[i];
}
