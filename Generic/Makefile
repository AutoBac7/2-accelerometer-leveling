CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2

all: test-leveling

test-leveling: levelling_controller.c levelling_math.c tests/test_levelling_controller.c
	$(CC) $(CFLAGS) levelling_controller.c levelling_math.c tests/test_levelling_controller.c -lm -o test-leveling
	./test-leveling

clean:
	rm -f test-leveling

.PHONY: all clean test-leveling
