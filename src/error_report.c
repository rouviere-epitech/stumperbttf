/*
** EPITECH PROJECT, 2026
** Head
** File description:
** Error reporting helpers for file operations.
*/

#include "my.h"

int report_open_error(char const *name)
{
    int error = errno;

    if (my_puterr("head: cannot open '") != SUCCESS)
        return HEAD_ERROR;
    if (my_puterr(name) != SUCCESS)
        return HEAD_ERROR;
    if (my_puterr("' for reading: ") != SUCCESS)
        return HEAD_ERROR;
    if (my_puterr(get_errno_message(error)) != SUCCESS)
        return HEAD_ERROR;
    if (my_puterr("\n") != SUCCESS)
        return HEAD_ERROR;
    return SUCCESS;
}

int report_read_error(char const *name)
{
    int error = errno;

    if (my_puterr("head: error reading '") != SUCCESS)
        return HEAD_ERROR;
    if (my_puterr(name) != SUCCESS)
        return HEAD_ERROR;
    if (my_puterr("': ") != SUCCESS)
        return HEAD_ERROR;
    if (my_puterr(get_errno_message(error)) != SUCCESS)
        return HEAD_ERROR;
    if (my_puterr("\n") != SUCCESS)
        return HEAD_ERROR;
    return SUCCESS;
}
