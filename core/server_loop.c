#include <netdb.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/time.h>

#include "server.h"
#include "command.h"
#include "protocol_io.h"
#include "log.h"

static void reap_children(int sig) {
	(void)sig;
	int saved = errno;
	while (waitpid(-1, NULL, WNOHANG) > 0);
	errno = saved;
}

static void set_timeouts(int fd, int seconds) {
	struct timeval tv = {
		.tv_sec = seconds,
		.tv_usec = 0
	};

	setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
	setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
}

static int listen_socket(const char *addr, const char *port) {
	struct addrinfo hints, *res, *p;
	int fd = -1;

	memset(&hints, 0, sizeof hints);
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;

	int rc = getaddrinfo(addr, port, &hints, &res);
	if (rc != 0) {
		log_error("getaddrinfo: %s", gai_strerror(rc));
		return -1;
	}

	for (p = res; p; p = p->ai_next) {
		fd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
		if (fd < 0) {
			continue;
		}

		int one = 1;
		setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);

		if (bind(fd, p->ai_addr, p->ai_addrlen) == 0 && listen(fd, 16) == 0)
			break;

		close(fd);
		fd = -1;
	}
	freeaddrinfo(res);

	if (fd < 0) {
		log_errno("cannot bind / listen on %s:%s", addr, port);
	}

	return fd;
}

static void handle_client(int fd, const char *storage_dir) {
	struct dacoi_req_header h;
	int r = recv_req_header(fd, &h);

	if (r == 0) {
		return;
	}

	if (r < 0) {
		log_errno("reading request header");
		return;
	}

	if (h.magic != DACOI_MAGIC || h.version != DACOI_VERSION) {
		log_error("bad magic or version");
		return;
	}

	const struct dacoi_command *cmd = command_by_id(h.cmd);
	if (!cmd) {
		log_error("unknown command %d", h.cmd);
		send_resp_header(fd, DACOI_ERROR, 0);
		return;
	}

	if (h.flags & ~cmd->known_flags) {
		log_error("%s: unsupported flags 0x%04x", cmd->name, h.flags);
		send_resp_header(fd, DACOI_ERROR, 0);
		return;
	}

	struct request req = {
		.fd = fd,
		.flags = h.flags,
		.payload_len = h.payload_len,
		.storage_dir = storage_dir,
	};

	log_info("command: %s", cmd->name);
	if (cmd->run_server(&req) < 0) {
		log_error("%s: failed", cmd->name);
	}
}

int server_run(const char *bind_addr, const char *port, const char *storage_dir) {
	int lfd = listen_socket(bind_addr, port);
	
	if (lfd < 0) {
		return -1;
	}
	
	struct sigaction sa = {
		.sa_handler = reap_children,
		.sa_flags = SA_RESTART | SA_NOCLDSTOP
	};
	sigemptyset(&sa.sa_mask);
	sigaction(SIGCHLD, &sa, NULL);

	log_info("listening on %s:%s", bind_addr, port);

	for (;;) {
		int cfd = accept(lfd, NULL, NULL);
		if (cfd < 0) {
			log_errno("accept");
			continue;
		}

		pid_t pid = fork();
		if (pid < 0) {
			log_errno("fork");
			close(cfd);
			continue;
		}

		if (pid == 0) {
			close(lfd);
			set_timeouts(cfd, 30);
			handle_client(cfd, storage_dir);
			close(cfd);
			_exit(0);
		}
		close(cfd);
	}
}
