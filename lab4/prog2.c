#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>

#include "commands.h"

static const char *paths[2] = { "./libimpl1.so", "./libimpl2.so" };

struct lib {
    void *handle;
    int (*prime_count)(int, int);
    int *(*sort)(int *, size_t);
    int index;
};

static int load_lib(int index, struct lib *l)
{
    void *handle;
    const char *err;

    handle = dlopen(paths[index], RTLD_NOW);
    if (handle == NULL) {
        fprintf(stderr, "error: %s\n", dlerror());
        return -1;
    }

    dlerror();
    *(void **)(&l->prime_count) = dlsym(handle, "prime_count");
    err = dlerror();
    if (err != NULL) {
        fprintf(stderr, "error: %s\n", err);
        dlclose(handle);
        return -1;
    }

    *(void **)(&l->sort) = dlsym(handle, "sort");
    err = dlerror();
    if (err != NULL) {
        fprintf(stderr, "error: %s\n", err);
        dlclose(handle);
        return -1;
    }

    l->handle = handle;
    l->index = index;
    return 0;
}

int main(void)
{
    struct lib cur, next;
    struct command cmd;
    int count;
    int *res;

    if (load_lib(0, &cur) == -1)
        die("error: failed to load the first library\n");

    for (;;) {
        read_command(&cmd, 1);
        if (cmd.type == CMD_EOF)
            break;

        if (cmd.type == CMD_SWITCH) {
            if (load_lib(1 - cur.index, &next) == 0) {
                dlclose(cur.handle);
                cur = next;
                printf("switched to %s\n", paths[cur.index]);
            } else {
                fprintf(stderr, "error: failed to switch, keeping %s\n",
                        paths[cur.index]);
            }
        } else if (cmd.type == CMD_PRIME) {
            count = cur.prime_count(cmd.a, cmd.b);
            if (count < 0)
                fprintf(stderr, "error: prime_count failed\n");
            else
                printf("%d\n", count);
        } else if (cmd.type == CMD_SORT) {
            res = cur.sort(cmd.arr, cmd.n);
            if (res == NULL)
                fprintf(stderr, "error: sort failed\n");
            else
                print_array(res, cmd.n);
            free(cmd.arr);
        }
        fflush(stdout);
    }

    dlclose(cur.handle);
    return 0;
}
