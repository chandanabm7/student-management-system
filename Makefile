CC     ?= gcc
CFLAGS := -std=c99 -Wall -Wextra -pedantic -Iinclude

all: sms

sms: src/student.c src/main.c include/student.h
	$(CC) $(CFLAGS) src/student.c src/main.c -o $@

run: sms
	./sms

test: src/student.c tests/test_student.c include/student.h
	$(CC) $(CFLAGS) -UNDEBUG src/student.c tests/test_student.c -o run_tests
	./run_tests

clean:
	rm -f sms run_tests

.PHONY: all run test clean
