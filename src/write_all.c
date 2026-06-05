/*
** EPITECH PROJECT, 2026
** Head
** File description:
** Low level output helpers based on write.
*/

#include "my.h"

int write_all(int fd, char const *buffer, size_t size)
{
    size_t written = 0;
    ssize_t status = 0;

    if (!buffer)
        return ERROR;
    while (written < size) {
        status = write(fd, buffer + written, size - written);
        if (status == WRITE_ERROR)
            return ERROR;
        written += (size_t)status;
    }
    return SUCCESS;
}
