/*
** EPITECH PROJECT, 2026
** HEAD
** File description:
** Human readable errno messages for supported errors.
*/

#include "my.h"

static const errno_entry_t ERRORS[] = {
    {EACCES, "Permission denied"},
    {EBADF, "Bad file descriptor"},
    {EFAULT, "Bad address"},
    {EINVAL, "Invalid argument"},
    {EISDIR, "Is a directory"},
    {ELOOP, "Too many levels of symbolic links"},
    {EMFILE, "Too many open files"},
    {ENAMETOOLONG, "File name too long"},
    {ENFILE, "Too many open files in system"},
    {ENOENT, "No such file or directory"},
    {ENOMEM, "Cannot allocate memory"},
    {ENOTDIR, "Not a directory"},
    {EIO, "Input/output error"},
};

char const *get_errno_message(int errnum)
{
    size_t index = 0;

    while (index < sizeof(ERRORS) / sizeof(ERRORS[0])) {
        if (ERRORS[index].code == errnum)
            return ERRORS[index].message;
        index++;
    }
    return "Unknown error";
}
