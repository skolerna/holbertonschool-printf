#include "main.h"
#include <stdarg.h>
#include <unistd.h>
#include <stdio.h>

/**
 * call_spec - find and call the specifier function
 * @specifier: character after %
 * @args: pointer to the argument list
 *
 * Return: printed characters, or -1 on error
 */
int call_spec(char specifier, va_list *args)
{
	char spec[2];
	int (*function)(va_list *);

	/* Store the specifier as a string */
	spec[0] = specifier;
	spec[1] = '\0';

	/*Find the matching function*/
	function = get_form_funct(spec);

	/* Print unknown specifiers as normal characters */
	if (function == NULL)
	{
		if (_putchar('%') == -1 || _putchar(specifier) == -1)
			return (-1);

		/* Return 2 because two characters were printed */
		return (2);
	}
	/* Call the selected function */
	return (function(args));
}

/**
 * _printf - create our own printf
 * @format: format string
 *
 * Return: number of printed characters
 */
int _printf(const char *format, ...)
{
	/* Index to read the format string */
	/* Counter for printed characters */
	int i = 0;
	int count = 0;
	int result;
	va_list args; /* List of variable arguments */

	/* Check if format is NULL */
	/* Return -1 to avoid a segfault */
	if (format == NULL)
		return (-1);

	/* Start reading variable arguments */
	va_start(args, format);

	/* Read format until '\0' */
	while (format[i] != '\0')
	{
		/* Check if the character is % */
		if (format[i] == '%')
		{
			/* Check if a character follows % */
			if (format[i + 1] == '\0')
			{
				va_end(args);
				return (-1);
			}

			/* Call the specifier function and get the result */
			result = call_spec(format[i + 1], &args);

			if (result == -1)
			{
				va_end(args);
				return (-1);
			}
			/* Add printed characters to count */
			count += result;
			i++;
		}
		else
		{
			/* Check if write in _putchar fails */
			if (_putchar(format[i]) == -1)
			{
				va_end(args);
				return (-1);
			}

			/* Count the printed character */
			count++;
		}
		/* Move to the next character */
		i++;
	}
	/* End variable arguments */
	va_end(args);
	return (count);
}
