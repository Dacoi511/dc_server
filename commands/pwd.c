#include <stdio.h>

#include "command.h"

static int pwd_parse_args(struct cmd_ctx *ctx, int argc, char **argv) {
	(void)ctx;
	(void)argv;

	if (argc != 1) {
		fprintf(stderr, "usage: dacoi pwd\n");
		return -1;
	}
	return 0;
}

static int pwd_run_client(struct cmd_ctx *ctx) {
	printf("/%s\n", ctx->cwd);
	return 0;
}

struct dacoi_command cmd_pwd = {
	.id = 0,
	.name = "pwd",
	.help = "print the current remote directory",
	.known_flags = 0,
	.local_only = 1,
	.parse_args = pwd_parse_args,
	.run_client = pwd_run_client,
	.run_server = NULL,
};
