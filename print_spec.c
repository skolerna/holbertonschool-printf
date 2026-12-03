#include "main.h"
#include <stdio.h>
#include <stdarg.h>

/**
 * form_char - Print a character
 * @args: list of arguments
 *
 * Return: 1 on success, -1 on error
 */
int form_char(va_list *args)
{
	int c;
	/* Get the next argument as an int */
	c = va_arg(*args, int);
	/* Print the character and check for errors */
	if (_putchar(c) == -1)
		return (-1);

	return (1);
}

/**
 * form_string - Print a string
 * @args: list of arguments
 *
 * Return: number of printed characters, or -1 on error
 */
int form_string(va_list *args)
{
	char *str; /* Pointer to the string */
	int i = 0;
	/* Get the string argument */
	str = va_arg(*args, char *);

	if (str == NULL)
		str = "(null)";

	while (str[i] != '\0')
	{
		/* Print the character and check for errors */
		if (_putchar(str[i]) == -1)
			return (-1);
		i++;
	}

	return (i);
}

/**
 * form_percent - Print a percent sign
 * @args: unused argument list
 *
 * Return: 1 on success, -1 on error
 */
int form_percent(va_list *args __attribute__((unused)))
{
	if (_putchar('%') == -1)
		return (-1);

	return (1);
}
