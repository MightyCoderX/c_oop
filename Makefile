CC := gcc
CFLAGS := -std=c99 -Wall -Wextra -pedantic
LIBS := #-pthread

main: main.c
	${CC} ${CFLAGS} $^ -o $@

main_debug: main.c
	${CC} ${CFLAGS} -g $^ -o $@

.PHONY: run
run: main
	./main

.PHONY: debug
debug: clean main_debug
	gdb

.PHONY: debug
check: main_debug
	valgrind -s ./$<

.PHONY: clean
clean:
	rm main

