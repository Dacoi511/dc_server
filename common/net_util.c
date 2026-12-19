#include <errno.h>
#include <sys/socket.h>

#include "net_util.h"

int send_all(int fd, const void *buffer, size_t n) {
	const char *p = buffer;
	size_t left = n;

	while(left > 0) {
		ssize_t w = send(fd, p, left, MSG_NOSIGNAL);
		if (w < 0) {
			if (errno == EINTR) {
				continue;
			}
			return -1;
		}
		p += w;
		left -= (size_t) w;
	}
	return 0;
}

ssize_t recv_all(int fd, void *buffer, size_t n) {
	char *p = buffer;
	size_t got = 0;

	while (got < n) {
		ssize_t rc = recv(fd, p + got, n - got, 0);
		if (rc < 0) {
			if (errno == EINTR) {
				continue;
			}
			return -1;
		}
		if (rc == 0) {
			if (got == 0) {
				return 0;
			}
			errno = ECONNRESET;
			return -1;
		}
		got += (size_t) rc;
	}
	return (ssize_t) got;
}
