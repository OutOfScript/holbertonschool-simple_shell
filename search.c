#include "shell.h"

/**
 * is_in - checks if a character is in a list
 * @c: the character
 * @list: the list of characters
 *
 * Return: 1 if it is, 0 otherwise (always 0 for '\0')
 */
int is_in(char c, char *list)
{
	for (; *list != '\0'; list++)
	{
		if (*list == c)
			return (1);
	}
	return (0);
}

/**
 * count_in - counts the first characters that are in a list
 * @s: the string
 * @list: the list of characters
 *
 * Return: the number of characters before the first one not in the list
 */
size_t count_in(char *s, char *list)
{
	size_t len = 0;

	while (s[len] != '\0' && is_in(s[len], list))
		len++;
	return (len);
}

/**
 * count_until - counts the characters before the first one of a list
 * @s: the string
 * @list: the list of characters
 *
 * Return: the number of characters, or the length if there is none
 */
size_t count_until(char *s, char *list)
{
	size_t len = 0;

	while (s[len] != '\0' && !is_in(s[len], list))
		len++;
	return (len);
}
