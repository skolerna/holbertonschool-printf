#include "main.h"
#include <stdio.h>

/**
* get_form_funct - allows for selecting the appropriate function
* @s: specifier
* Return: the appropriate function to call
 */

int (*get_form_funct(char *s))(va_list *)
{
	form_t ops[] = {
		{"c", form_char},
		{"s", form_string},
		{"%", form_percent},
		{"d", form_int},
		{"i", form_int},
		{NULL, NULL}
	};

	int i = 0;

	if (s == NULL)
		return (NULL);

	/* Move to the next item in the list */
	for (; ops[i].format_conversion != NULL ; i++)
	{
		/* s[1] == '\0' to check if s is only one character */
		if (s[0] == ops[i].format_conversion[0] && s[1] == '\0')
			return (ops[i].f);
	}
	return (NULL);
}
