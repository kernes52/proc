#ifndef CUSTOM_GETLINE_H
#define CUSTOM_GETLINE_H

#include <stddef.h>

/* Деякі платформи не мають типу ssize_t — визначимо власний */
typedef long ssize_t;

/* Функція custom_getline: копіює рядок source у буфер lineptr */
ssize_t custom_getline(char **lineptr, size_t *n, const char *source);

#endif
