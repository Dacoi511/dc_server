#include <stdio.h>

#include "command.h"
#include "protocol_io.h"
#include "log.h"

/// ping has no arguments
static int ping_parse_args(struct cmd_ctx *ctx, int argc, char **argv) {
	(void)ctx;
	(void)argc;
	(void)argv;

	return 0;
}

static int ping_run_client(struct cmd_ctx *ctx) {
	struct dacoi_resp_header resp;

	if (send_req_header(ctx->fd, DACOI_CMD_PING, 0, 0) < 0) {
		log_errno("ping: send failed");
		return -1;
	}

	if (recv_resp_header(ctx->fd, &resp) <= 0) {
		log_errno("ping: no response");
		return -1;
	}

	if (resp.status != DACOI_OK) {
		log_error("ping: server returned status %d", resp.status);
		return -1;
	}

	puts("pong");
	return 0;
}

static int ping_run_server(struct request *req) {
	return send_resp_header(req->fd, DACOI_OK, 0);
}

const struct dacoi_command cmd_ping = {
	.id = DACOI_CMD_PING,
	.name = "ping",
	.help = "check that the server is alive",
	.known_flags = 0,
	.parse_args = ping_parse_args,
	.run_client = ping_run_client,
	.run_server = ping_run_server,
};
