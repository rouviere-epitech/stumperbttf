/*
** EPITECH PROJECT, 2026
** HEAD
** File description:
** File and stream processing logic.
*/

#include "my.h"

static int process_buffer(char *buffer, ssize_t size, size_t *lines)
{
    size_t index = 0;
    int is_newline = 0;

    while (index < (size_t)size) {
        is_newline = (buffer[index] == '\n');
        if (is_newline)
            *lines -= 1;
        if (is_newline && *lines == 0 &&
            write_all(STDOUT, buffer, index + 1) == ERROR)
            return HEAD_ERROR;
        if (is_newline && *lines == SUCCESS)
            return SUCCESS;
        index++;
    }
    return INVALID;
}

static int process_lines(int fd, char const *name, size_t count)
{
    char buffer[BUFFER_SIZE];
    ssize_t size = 0;
    int result = 0;

    if (count == 0)
        return SUCCESS;
    while (1) {
        size = read(fd, buffer, BUFFER_SIZE);
        if (size < 0)
            return report_read_error(name);
        if (size == 0)
            return SUCCESS;
        result = process_buffer(buffer, size, &count);
        if (result == -1)
            return HEAD_ERROR;
        if (result == 0)
            return SUCCESS;
        if (write_all(STDOUT, buffer, (size_t)size) == WRITE_ERROR)
            return HEAD_ERROR;
    }
}

static int process_bytes(int fd, char const *name, size_t count)
{
    char buffer[BUFFER_SIZE];
    ssize_t size = 0;
    size_t to_write = 0;

    if (count == 0)
        return SUCCESS;
    while (count > 0) {
        size = read(fd, buffer, BUFFER_SIZE);
        if (size < 0)
            return report_read_error(name);
        if (size == 0)
            return SUCCESS;
        to_write = (size_t)size;
        if (to_write > count)
            to_write = count;
        if (write_all(STDOUT, buffer, to_write) == ERROR)
            return HEAD_ERROR;
        count -= to_write;
    }
    return SUCCESS;
}

static int process_stream(int fd, char const *name,
    head_options_t const *options)
{
    if (options->mode == HEAD_LINES)
        return process_lines(fd, name, options->count);
    return process_bytes(fd, name, options->count);
}

static int should_print_header(head_options_t *options)
{
    if (options->header_mode == HEAD_HEADER_QUIET)
        return SUCCESS;
    if (options->header_mode == HEAD_HEADER_VERBOSE)
        return INVALID;
    return options->file_count > 1;
}

static int process_single_stream(int fd, char const *name,
    head_options_t const *options, int print_header_flag)
{
    if (print_header_flag && print_header(name) == -1)
        return HEAD_ERROR;
    return process_stream(fd, name, options);
}

static int process_file(char const *name, head_options_t *options,
    int print_header_flag, int separator_needed)
{
    int fd = 0;
    int status = 0;

    if (separator_needed == 1 && print_header_flag == 1
        && my_putchar('\n') != SUCCESS)
        return HEAD_ERROR;
    if (strings_equal(name, "-"))
        return process_single_stream(STDIN_FILENO, STDIN_NAME, options,
            print_header_flag);
    fd = open(name, O_RDONLY);
    if (fd == -1)
        return report_open_error(name);
    status = process_single_stream(fd, name, options, print_header_flag);
    if (close(fd) == -1)
        status = 1;
    return status;
}

static int process_all_files(head_options_t *options,
    int print_header_flag)
{
    int index = 0;
    int separator_needed = 0;
    int status = 0;
    int current_status = 0;

    while (index < options->file_count) {
        current_status = process_file(options->files[index],
            options, print_header_flag, separator_needed);
        if (current_status == -1)
            return HEAD_ERROR;
        if (current_status == 1)
            status = 1;
        if (current_status == 0)
            separator_needed = 1;
        index++;
    }
    return status;
}

int process_inputs(head_options_t *options)
{
    int print_header_flag = should_print_header(options);

    if (options->file_count == 0)
        return process_single_stream(STDIN_FILENO,
            STDIN_NAME,
            options,
            print_header_flag);
    return process_all_files(options, print_header_flag);
}
