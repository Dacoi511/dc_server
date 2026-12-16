#include <stdio.h>
#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>

#include "log.h"
#include "server.h"

int main(int argc, char **argv) {
	if (argc < 2) {
		fprintf(stderr, "usage:	%s <port> [bind_addr] [storage_dir]\n", argv[0]);
		return 1;
	}

	const char *port = argv[1];
	const char *addr = argc > 2 ? argv[2] : "127.0.0.1";
	const char *storage = argc > 3 ? argv[3] : "./storage";

	return server_run(addr, port, storage) < 0 ? 1 : 0;
}
