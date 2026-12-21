#include "shell.h"

/**
 * resize - moves a memory block to a new one with another size
 * @old: the block to move (it is freed), or NULL
 * @old_size: the number of bytes to keep
 * @new_size: the size of the new block
 *
 * Return: the new block, or NULL if malloc fails (old is not freed)
 */
void *resize(void *old, size_t old_size, size_t new_size)
{
	void *new = malloc(new_size);

	if (new == NULL)
		return (NULL);

	if (old != NULL)
		copy_chars(new, old, old_size);
	free(old);
	return (new);
}

/**
 * read_line - reads one line, like getline
 * @line: the address of the line, it grows when needed
 * @size: the address of the allocated size
 * @fd: the file descriptor to read from
 *
 * The static buffer keeps the characters that were read but not used yet,
 * so read is only called when the buffer is empty.
 *
 * Return: the number of characters, or -1 at the end of the file
 */
ssize_t read_line(char **line, size_t *size, int fd)
{
	static char buffer[READ_SIZE];
	static ssize_t start, end;
	size_t len = 0;
	char *new, c = '\0';

	while (c != '\n')
	{
		if (start >= end)
		{
			start = 0;
			end = read(fd, buffer, READ_SIZE);
			if (end <= 0)
				break;
		}

		/* keep room for this character and the final '\0' */
		if (len + 2 > *size)
		{
			new = resize(*line, len, *size * 2 + READ_SIZE);
			if (new == NULL)
				return (-1);
			*line = new;
			*size = *size * 2 + READ_SIZE;
		}

		c = buffer[start];
		start++;
		(*line)[len] = c;
		len++;
	}

	if (len == 0)
		return (-1);
	(*line)[len] = '\0';
	return (len);
}
