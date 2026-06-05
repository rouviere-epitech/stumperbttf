/*
** EPITECH PROJECT, 2026
** HEAD
** File description:
** Error reporting helpers for file operations.
*/

#include "my.h"

int report_open_error(char const *name)
{
    int error = errno;

    if (my_puterr("head: cannot open '") != SUCCESS)
        return -1;
    if (my_puterr(name) != SUCCESS)
        return -1;
    if (my_puterr("' for reading: ") != SUCCESS)
        return -1;
    if (my_puterr(get_errno_message(error)) != SUCCESS)
        return -1;
    if (my_puterr("\n") != SUCCESS)
        return -1;
    return 0;
}

int report_read_error(char const *name)
{
    int error = errno;

    if (my_puterr("head: error reading '") != SUCCESS)
        return -1;
    if (my_puterr(name) != SUCCESS)
        return -1;
    if (my_puterr("': ") != SUCCESS)
        return -1;
    if (my_puterr(get_errno_message(error)) != SUCCESS)
        return -1;
    if (my_puterr("\n") != SUCCESS)
        return -1;
    return 0;
}
