CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address,undefined -Iinclude
LDFLAGS = -fsanitize=address,undefined

SRC = $(wildcard common/*.c commands/*.c core/*.c)
OBJ = $(SRC:%.c=build/%.o)

all: build/dacoi

build/dacoi: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build

build/test_net_util: tests/test_net_util.c common/net_util.c common/log.c
	@mkdir -p build
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

test: build/test_net_util
	./build/test_net_util

.PHONY: all clean test
