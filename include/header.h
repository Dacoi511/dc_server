#ifndef DACOI_HEADER_H
#define DACOI_HEADER_H

#include <stdint.h>
#include <protocol.h>

void req_header_pack(const struct dacoi_req_header *h, uint8_t out[DACOI_REQ_HEADER_SIZE]);
void req_header_unpack(const uint8_t in[DACOI_REQ_HEADER_SIZE], struct dacoi_req_header *h);

void resp_header_pack(const struct dacoi_resp_header *h, uint8_t out[DACOI_RESP_HEADER_SIZE]);
void resp_header_unpack(const uint8_t in[DACOI_RESP_HEADER_SIZE], struct dacoi_resp_header *h);

#endif
