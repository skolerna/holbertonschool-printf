#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>

/**
 * struct format_conversion - structure for format conversion
 * @format_conversion: conversion format
 * @f: associated function
 */
typedef struct format_conversion
{
	char *format_conversion;
	int (*f)(va_list *);
} form_t;

/* Get the argument passed to the function*/
int form_char(va_list *args);
int form_string(va_list *args);
int form_percent(va_list *args);
int form_int(va_list *args);

/* Select the function matching the specifier */
int (*get_form_funct(char *s))(va_list *);

int _printf(const char *format, ...);
int _putchar(char c);
int call_spec(char specifier, va_list *args);

#endif
