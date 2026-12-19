#include <sys/types.h>
#include <string.h>

#include "protocol_io.h"
#include "header.h"
#include "net_util.h"

int send_req_header(int fd, uint8_t cmd, uint16_t flags, uint64_t payload_len) {
	struct dacoi_req_header h = {
		.magic = DACOI_MAGIC,
		.version = DACOI_VERSION,
		.cmd = cmd,
		.flags = flags,
		.payload_len = payload_len
	};

	uint8_t buf[DACOI_REQ_HEADER_SIZE];
	req_header_pack(&h, buf);

	return send_all(fd, buf, sizeof buf);
}

int recv_req_header(int fd, struct dacoi_req_header *h) {
	uint8_t buf[DACOI_REQ_HEADER_SIZE];
	ssize_t r = recv_all(fd, buf, sizeof buf);
	
	if (r <= 0) {
		return (int)r;
	}
	req_header_unpack(buf, h);
	return 1;
}

int send_resp_header(int fd, uint16_t status, uint64_t payload_len) {
	struct dacoi_resp_header h = {
		.status = status,
		.payload_len = payload_len
	};

	uint8_t buf[DACOI_RESP_HEADER_SIZE];
	resp_header_pack(&h, buf);

	return send_all(fd, buf, sizeof buf);
}

int recv_resp_header(int fd, struct dacoi_resp_header *h) {
	uint8_t buf[DACOI_RESP_HEADER_SIZE];
	ssize_t r = recv_all(fd, buf, sizeof buf);

	if (r <= 0) {
		return (int)r;
	}

	resp_header_unpack(buf, h);
	return 1;
}

int send_dir(int fd, const char *dir) {
	size_t n = strlen(dir);
	uint8_t len;

	if (n > DACOI_MAX_NAME_LEN) {
		return -1;
	}

	len = (uint8_t)n;
	if (send_all(fd, &len, 1) < 0) {
		return -1;
	}
	
	return n ? send_all(fd, dir, n) : 0;
}

int recv_dir(int fd, char *out, size_t *len) {
	uint8_t n;

	if (recv_all(fd, &n, 1) <= 0) {
		return -1;
	}

	if (n > 0 && recv_all(fd, out, n) <= 0) {
		return -1;
	}
	out[n] = '\0';
	*len = n;
	return 0;
}

const char *dacoi_status_str(uint16_t status) {
	switch(status) {
		case DACOI_OK: 
			return "ok";
		case DACOI_ERROR:
			return "server error";
		case DACOI_BAD_REQUEST:
			return "malformed request";
		case DACOI_BAD_NAME:
			return "invalid file name";
		case DACOI_TOO_LARGE:
			return "file too large";
		case DACOI_NO_SPACE:
			return "not enough space on the server";
		case DACOI_NO_FREE_NAME:
			return "could not find a free file name";
		case DACOI_NOT_FOUND:
			return "not found";
		case DACOI_NOT_A_DIR:
			return "not a directory";
		case DACOI_IS_A_DIR:
			return "is a directory";
		case DACOI_NOT_EMPTY:
			return "directory not empty";
		default:
			return "unknown status";
	}
}
