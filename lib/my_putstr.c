/*
** EPITECH PROJECT, 2025
** Head
** File description:
** Prints a string to the standard output
*/

#include <unistd.h>
#include "my.h"

int my_putstr(char const *str)
{
    if (!str)
        return ERROR;
    if (write(STDOUT, str, my_strlen(str)) == WRITE_ERROR)
        return ERROR;
    return SUCCESS;
}
