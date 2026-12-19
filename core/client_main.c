#include <stdio.h>
#include <netdb.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "command.h"
#include "log.h"
#include "client_state.h"

static void usage(const char *prog) {
	fprintf(stderr, "usage: %s [-H host] [-p port] <command> [args]\ndefaults: host 127.0.0.1, port 5000\n", prog);
}

static int connect_to(const char *host, const char *port) {
	struct addrinfo hints, *res, *p;
	int fd = -1;

	memset(&hints, 0, sizeof hints);
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;

	int rc = getaddrinfo(host, port, &hints, &res);
	if (rc != 0) {
		log_error("getaddrinfo: %s", gai_strerror(rc));
		return -1;
	}

	for (p = res; p; p = p->ai_next) {
		fd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
		if (fd < 0) {
			continue;
		}
		if (connect(fd, p->ai_addr, p->ai_addrlen) == 0) {
			break;
		}
		close(fd);
		fd = -1;
	}
	
	freeaddrinfo(res);

	if (fd < 0) {
		log_errno("cannot connect to %s:%s", host, port);
	}
	return fd;
}

int main(int argc, char **argv) {
	const char *host = "127.0.0.1";
	const char *port = "5000";
	int opt;

	while ((opt = getopt(argc, argv, "+H:p:")) != -1) {
		switch (opt) {
			case 'H': host = optarg;
				  break;
			case 'p': port = optarg;
				  break;
			default: usage(argv[0]);
				 return 1;
		}
	}

	if (optind >= argc) {
		usage(argv[0]);
		return 1;
	}
	
	const struct dacoi_command *cmd = command_by_name(argv[optind]);
	if (!cmd) {
		log_error("unknown command: %s", argv[optind]);
		return 1;
	}
	
	char cwd[DACOI_MAX_NAME_LEN + 1];
	if (state_load_cwd(host, port, cwd, sizeof cwd) < 0)
		return 1;

	struct cmd_ctx ctx = {
		.host = host,
		.port = port,
		.cwd = cwd,
		.fd = -1
	};

	if (cmd->parse_args(&ctx, argc - optind, argv + optind) < 0) {
		return 1;
	}

	if (!cmd->local_only) {
		ctx.fd = connect_to(host, port);
		if (ctx.fd < 0) {
			return 1;
		}	
	}

	int rc = cmd->run_client(&ctx);
	if (ctx.fd >= 0) {
		close(ctx.fd);
	}

	return rc < 0 ? 1 : 0;
}
