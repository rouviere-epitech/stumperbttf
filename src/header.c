/*
** EPITECH PROJECT, 2026
** HEAD
** File description:
** Header printing for multi-file outputs.
*/

#include "my.h"

int print_header(char const *name)
{
    if (my_putstr("==> ") == WRITE_ERROR)
        return HEAD_ERROR;
    if (my_putstr(name) == WRITE_ERROR)
        return HEAD_ERROR;
    if (my_putstr(" <==\n") == WRITE_ERROR)
        return HEAD_ERROR;
    return SUCCESS;
}
