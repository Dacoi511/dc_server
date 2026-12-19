#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "client_state.h"
#include "command.h"
#include "log.h"
#include "path.h"
#include "protocol_io.h"
#include "storage.h"
#include "validate.h"

static char target[DACOI_MAX_NAME_LEN + 1];

static int cd_parse_args(struct cmd_ctx *ctx, int argc, char **argv) {
	const char *arg;

	if (argc == 1) {
		arg = "/";
	}
	else if (argc == 2) {
		arg = argv[1];
	}
	else {
		fprintf(stderr, "usage: dacoi cd [dir]\n");
		return -1;
	}

	if (path_resolve(ctx->cwd, arg, target, sizeof target) < 0) {
		log_error("path goes above the root or is too long");
		return -1;
	}

	if (target[0] && !path_is_valid(target, strlen(target))) {
		log_error("invalid path");
		return -1;
	}
	return 0;
}

static int cd_run_client(struct cmd_ctx *ctx) {
	struct dacoi_resp_header resp;

	if (send_req_header(ctx->fd, DACOI_CMD_CD, 0, 1 + (uint64_t)strlen(target)) < 0 || 
			send_dir(ctx->fd, target) < 0) {
		log_errno("cd: sending request");
		return -1;
	}

	int r = recv_resp_header(ctx->fd, &resp);
	if (r == 0) {
		log_error("cd: server closed the connection");
		return -1;
	}
	if (r < 0) {
		log_error("cd: reading response");
		return -1;
	}
	if (resp.status != DACOI_OK) {
		log_error("cd: %s", dacoi_status_str(resp.status));
		return -1;
	}

	return state_save_cwd(ctx->host, ctx->port, target);
}

static int cd_run_server(struct request *req) {
	char dir[DACOI_MAX_NAME_LEN + 1];
	char full[PATH_MAX];
	size_t dir_len;

	if (req->payload_len < 1 || req->payload_len > 1 + DACOI_MAX_NAME_LEN) {
		send_resp_header(req->fd, DACOI_BAD_REQUEST, 0);
		return -1;
	}
	if (recv_dir(req->fd, dir, &dir_len) < 0) {
		log_error("cd: cannot read directory");
		return -1;
	}
	if (req->payload_len != 1 + (uint64_t)dir_len) {
		send_resp_header(req->fd, DACOI_BAD_REQUEST, 0);
		return -1;
	}

	uint16_t status = storage_resolve_dir(req->storage_dir, dir, dir_len, full, sizeof full);
	if (send_resp_header(req->fd, status, 0) < 0) {
		log_errno("cd: sending response");
		return -1;
	}
	return 0;
}

const struct dacoi_command cmd_cd = {
	.id = DACOI_CMD_CD,
	.name = "cd",
	.help = "change the current remote directory",
	.known_flags = 0,
	.parse_args = cd_parse_args,
	.run_client = cd_run_client,
	.run_server = cd_run_server,
};
