CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address,undefined -Iinclude
LDFLAGS = -fsanitize=address,undefined

COMMON_SRC = $(wildcard common/*.c commands/*.c) core/registry.c
SERVER_SRC = core/server_main.c core/server_loop.c
CLIENT_SRC = core/client_main.c

COMMON_OBJ = $(COMMON_SRC:%.c=build/%.o)
SERVER_OBJ = $(SERVER_SRC:%.c=build/%.o)
CLIENT_OBJ = $(CLIENT_SRC:%.c=build/%.o)
ALL_OBJ = $(COMMON_OBJ) $(SERVER_OBJ) $(CLIENT_OBJ)

all: build/dacoi build/dacoi-server

build/dacoi: $(CLIENT_OBJ) $(COMMON_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

build/dacoi-server: $(SERVER_OBJ) $(COMMON_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(ALL_OBJ:.o=.d)

build/test_net_util: tests/test_net_util.c common/net_util.c common/log.c
	@mkdir -p build
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

build/test_header: tests/test_header.c common/header.c
	@mkdir -p build
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

build/test_validate: tests/test_validate.c common/validate.c
	@mkdir -p build
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

build/test_path: tests/test_path.c common/path.c
	@mkdir -p build
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

build/test_protocol_io: tests/test_protocol_io.c common/protocol_io.c common/header.c common/net_util.c
	@mkdir -p build
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

test: build/test_net_util build/test_header build/test_validate build/test_path build/test_protocol_io
	./build/test_net_util
	./build/test_header
	./build/test_validate
	./build/test_path
	./build/test_protocol_io

clean:
	rm -rf build

.PHONY: all clean test
