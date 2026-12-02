#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "commands.h"

void die(const char *msg)
{
    if (write(STDERR_FILENO, msg, strlen(msg)) == -1)
        _exit(EXIT_FAILURE);
    exit(EXIT_FAILURE);
}

static int next_int(char **p, int *value)
{
    char *end;
    long v;

    while (**p == ' ' || **p == '\t')
        (*p)++;
    if (**p == '\0' || **p == '\n' || **p == '\r')
        return 0;

    errno = 0;
    v = strtol(*p, &end, 10);
    if (end == *p || errno == ERANGE || v < INT_MIN || v > INT_MAX)
        return -1;
    if (*end != '\0' && *end != ' ' && *end != '\t' && *end != '\n' &&
        *end != '\r')
        return -1;

    *value = (int)v;
    *p = end;
    return 1;
}

void read_command(struct command *cmd, int allow_switch)
{
    static char *line = NULL;
    static size_t cap = 0;
    ssize_t len;
    char *p;
    int num, r;

    cmd->arr = NULL;
    cmd->n = 0;

    while ((len = getline(&line, &cap, stdin)) != -1) {
        if (memchr(line, '\0', (size_t)len) != NULL) {
            fprintf(stderr, "error: line contains a NUL byte\n");
            continue;
        }

        p = line;
        r = next_int(&p, &num);
        if (r == 0)
            continue;
        if (r < 0) {
            fprintf(stderr, "error: unknown command\n");
            continue;
        }

        if (num == 0 && allow_switch) {
            if (next_int(&p, &num) != 0) {
                fprintf(stderr, "error: command 0 takes no arguments\n");
                continue;
            }
            cmd->type = CMD_SWITCH;
            return;
        }

        if (num == 1) {
            int a, b;

            if (next_int(&p, &a) != 1 || next_int(&p, &b) != 1 ||
                next_int(&p, &num) != 0 || a < 1 || a > b) {
                fprintf(stderr, "error: usage: 1 a b (1 <= a <= b)\n");
                continue;
            }
            cmd->type = CMD_PRIME;
            cmd->a = a;
            cmd->b = b;
            return;
        }

        if (num == 2) {
            size_t n = 0, size = 16;
            int *arr = malloc(size * sizeof(int));
            int bad = 0;

            if (arr == NULL)
                die("error: out of memory\n");

            while ((r = next_int(&p, &num)) == 1) {
                if (n == size) {
                    int *tmp;

                    size *= 2;
                    tmp = realloc(arr, size * sizeof(int));
                    if (tmp == NULL)
                        die("error: out of memory\n");
                    arr = tmp;
                }
                arr[n++] = num;
            }
            if (r < 0)
                bad = 1;

            if (bad || n == 0) {
                fprintf(stderr, "error: usage: 2 x1 x2 ... xn (integers)\n");
                free(arr);
                continue;
            }
            cmd->type = CMD_SORT;
            cmd->arr = arr;
            cmd->n = n;
            return;
        }

        fprintf(stderr, allow_switch ? "error: unknown command (use 0, 1 or 2)\n"
                                     : "error: unknown command (use 1 or 2)\n");
    }

    if (ferror(stdin))
        die("error: failed to read from stdin\n");

    free(line);
    line = NULL;
    cap = 0;
    cmd->type = CMD_EOF;
}

void print_array(const int *arr, size_t n)
{
    size_t i;

    for (i = 0; i < n; i++)
        printf(i ? " %d" : "%d", arr[i]);
    printf("\n");
}
