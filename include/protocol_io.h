#ifndef DACOI_PROTOCOL_IO_H
#define DACOI_PROTOCOL_IO_H

#include <stdint.h>

#include "protocol.h"

int send_req_header(int fd, uint8_t cmd, uint16_t flags, uint64_t payload_len);
int recv_req_header(int fd, struct dacoi_req_header *h);

int send_resp_header(int fd, uint16_t status, uint64_t payload_len);
int recv_resp_header(int fd, struct dacoi_resp_header *h);

int send_dir(int fd, const char *dir);
int recv_dir(int fd, char *out, size_t *len);

const char *dacoi_status_str(uint16_t status);

#endif
