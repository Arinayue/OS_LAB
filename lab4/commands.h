#ifndef COMMANDS_H
#define COMMANDS_H

#include <stddef.h>

enum cmd_type {
    CMD_EOF,
    CMD_SWITCH,
    CMD_PRIME,
    CMD_SORT
};

struct command {
    enum cmd_type type;
    int a, b;
    int *arr;
    size_t n;
};

void die(const char *msg);

void read_command(struct command *cmd, int allow_switch);

void print_array(const int *arr, size_t n);

#endif
