/*
** EPITECH PROJECT, 2026
** HEAD
** File description:
** Include files
*/

#ifndef MY_H
    #define MY_H

    #include <errno.h>
    #include <fcntl.h>
    #include <limits.h>
    #include <stddef.h>
    #include <stdint.h>
    #include <unistd.h>
    #include <stdlib.h>

    #define SUCCESS 0
    #define STDOUT 1
    #define STDERR 2
    #define NB_CHAR 1
    #define WRITE_ERROR -1
    #define ERROR 84
    #define FAIL 2
    #define INVALID 1
    #define HEAD_ERROR -1
    #define BUFFER_SIZE 4096
    #define DEFAULT_COUNT 10
    #define STDIN_NAME "standard input"
    #define NB_MIN '0'
    #define NB_MAX '9'

typedef enum head_mode_e {
    HEAD_LINES = 0,
    HEAD_BYTES = 1
} head_mode_t;

typedef struct errno_entry_s {
    int code;
    char const *message;
} errno_entry_t;

typedef enum head_header_mode_e {
    HEAD_HEADER_AUTO = 0,
    HEAD_HEADER_QUIET = 1,
    HEAD_HEADER_VERBOSE = 2
} head_header_mode_t;

typedef struct head_options_s {
    enum head_mode_e mode;
    enum head_header_mode_e header_mode;
    size_t count;
    char **files;
    int file_count;
} head_options_t;

int my_puterr(char const *str);
int is_digit(char c);
int my_put_nbr(int nb);
size_t my_strlen(char const *str);
int my_putchar(char c);
int my_putstr(char const *str);
int is_digit(char c);
int write_all(int fd, char const *buffer, size_t size);
int write_char(int fd, char c);
int write_str(int fd, char const *str);
int write_number(int fd, size_t number);
int strings_equal(char const *first, char const *second);
int string_starts_with(char const *str, char const *prefix);
int parse_count(char const *str, size_t *count);
int parse_options(int argc, char **argv, head_options_t *options);
char const *get_errno_message(int errnum);
int report_open_error(char const *name);
int report_read_error(char const *name);
int print_header(char const *name);
int process_inputs(head_options_t *options);

#endif
