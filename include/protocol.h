#ifndef DACOI_PROTOCOL_H
#define DACOI_PROTOCOL_H

#include <stdint.h>

/// protocol identifier
#define DACOI_MAGIC 0x44414349u /// DACI in ascii
#define DACOI_VERSION 1

/// headers
#define DACOI_REQ_HEADER_SIZE 16 
#define DACOI_RESP_HEADER_SIZE 10

/// limits
#define DACOI_MAX_NAME_LEN 255
#define DACOI_MAX_FILE_SIZE (100ULL * 1024 * 1024 * 1024) /// 100 GBs
#define DACOI_CHUNK_SIZE (64 * 1024)

/// commands
enum dacoi_cmd {
	DACOI_CMD_PING = 1,
	DACOI_CMD_PUSH = 2,
	DACOI_CMD_PULL = 3,
	DACOI_CMD_LS = 4,
	DACOI_CMD_RM = 5,
	DACOI_CMD_MKDIR = 6,
	DACOI_CMD_CD = 7
};
	
/// status codes
enum dacoi_status {
	DACOI_OK = 0,
	DACOI_ERROR = 1,
	DACOI_BAD_REQUEST = 2,
	DACOI_BAD_NAME = 3,
	DACOI_TOO_LARGE = 4,
	DACOI_NO_SPACE = 5,
	DACOI_NO_FREE_NAME = 6,
	DACOI_NOT_FOUND = 7,
	DACOI_NOT_A_DIR = 8,
	DACOI_IS_A_DIR = 9,
	DACOI_NOT_EMPTY = 10
};

/// headers
struct dacoi_req_header {
	uint32_t magic;       /// 4 magic + 1 version + 1 cmd + 2 flags + 8 len
	uint8_t version;
	uint8_t cmd;
	uint16_t flags;
	uint64_t payload_len;
};

struct dacoi_resp_header {
	uint16_t status;
	uint64_t payload_len;
};

#endif /* dacoi protocol header file */
