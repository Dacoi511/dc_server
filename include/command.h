#ifndef DACOI_COMMAND_H
#define DACOI_COMMAND_H

#include <stdint.h>

#include "protocol.h"

/// server side
struct request {
	int fd; // client socket
	uint16_t flags; // din header
	uint64_t payload_len;
	const char *storage_dir; // folderul de stocare
};

/// client side
struct cmd_ctx {
	const char *host;
	const char *port;
	const char *cwd; // cwd
	int fd; // connected socket
	uint16_t flags; // le seteaza parse_args
	int argc; // ce ramane (ex: filename)
	char **argv;
};

struct dacoi_command {
	uint8_t id;
	const char *name;
	const char *help;
	uint16_t known_flags; // flaguri disponibile
	int local_only; // 1: command is local, 0 otherwise
	
	int (*parse_args)(struct cmd_ctx *ctx, int argc, char **argv);
	int (*run_client)(struct cmd_ctx *ctx);
	int (*run_server)(struct request *req);
};

/// registry
const struct dacoi_command *command_by_id(uint8_t id);
const struct dacoi_command *command_by_name(const char *name);

#endif
