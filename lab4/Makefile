CC = gcc
CFLAGS = -O2 -Wall -Wextra

all: libimpl1.so libimpl2.so prog1 prog2

libimpl1.so: impl1.c contracts.h
	$(CC) $(CFLAGS) -fPIC -shared -o libimpl1.so impl1.c

libimpl2.so: impl2.c contracts.h
	$(CC) $(CFLAGS) -fPIC -shared -o libimpl2.so impl2.c

prog1: prog1.c commands.c commands.h contracts.h libimpl1.so
	$(CC) $(CFLAGS) -o prog1 prog1.c commands.c -L. -Wl,-rpath,'$$ORIGIN' -limpl1

prog2: prog2.c commands.c commands.h contracts.h
	$(CC) $(CFLAGS) -o prog2 prog2.c commands.c -ldl

test: all
	sh test.sh

clean:
	rm -f libimpl1.so libimpl2.so prog1 prog2

.PHONY: all test clean
