#include <stdio.h>
#include <stdlib.h>

#include "commands.h"
#include "contracts.h"

int main(void)
{
    struct command cmd;
    int count;
    int *res;

    for (;;) {
        read_command(&cmd, 0);
        if (cmd.type == CMD_EOF)
            break;

        if (cmd.type == CMD_PRIME) {
            count = prime_count(cmd.a, cmd.b);
            if (count < 0)
                fprintf(stderr, "error: prime_count failed\n");
            else
                printf("%d\n", count);
        } else if (cmd.type == CMD_SORT) {
            res = sort(cmd.arr, cmd.n);
            if (res == NULL)
                fprintf(stderr, "error: sort failed\n");
            else
                print_array(res, cmd.n);
            free(cmd.arr);
        }
        fflush(stdout);
    }
    return 0;
}
