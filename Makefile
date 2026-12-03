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

.PHONY: all clean
