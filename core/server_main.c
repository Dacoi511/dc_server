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

	if (mkdir(storage, 0700) < 0 && errno != EEXIST) {
		log_errno("cannot create storage dir %s", storage);
		return 1;
	}
	
	struct stat st;
	if (stat(storage, &st) < 0 || !S_ISDIR(st.st_mode)) {
		log_errno("%s is not a directory", storage);
		return 1;
	}

	if (access(storage, W_OK) < 0) {
		log_errno("cannot write to %s", storage);
		return 1;
	}

	return server_run(addr, port, storage) < 0 ? 1 : 0;
}
