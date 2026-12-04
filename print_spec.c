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

/**
 * recurciv_int - Recurcive function
 * @n: integer number to print
 *
 * Return: number of digits printed, -1 on error
 */
int recurciv_int(long n)
{
	int count = 0;

	/* Recursively print and count the preceding digits */
	if (n >= 10)
	{
		count = recurciv_int(n / 10);
		if (count == -1)
			return (-1);
	}

	/* Print the last digit and check for errors */
	if (_putchar('0' + (n % 10)) == -1)
		return (-1);

	/* Add the current digit to the total count */
	return (count + 1);
}

/**
 * form_int - Print an integer
 * @args: list of arguments
 *
 * Return: number of printed characters, or -1 on error
 */
int form_int(va_list *args)
{
	long n;
	int count = 0;
	int recu;

	/* Get the next argument as an int */
	n = va_arg(*args, int);

	/*to print a negative sign if the number n is negative*/
	if (n < 0)
	{
		if (_putchar('-') == -1)
			return (-1);
		n = -n;

		/*to count the negative sign*/
		count = count + 1;
	}

	/*call of the recurcive function*/
	recu = recurciv_int(n);
	if (recu == -1)
		return (-1);
	count += recu;

	return (count);
}
