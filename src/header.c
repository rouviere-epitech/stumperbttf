/*
** EPITECH PROJECT, 2026
** HEAD
** File description:
** Header printing for multi-file outputs.
*/

#include "my.h"

int print_header(char const *name)
{
    if (my_putstr("==> ") == -1)
        return -1;
    if (my_putstr(name) == -1)
        return -1;
    if (my_putstr(" <==\n") == -1)
        return -1;
    return 0;
}
