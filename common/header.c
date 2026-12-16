#include <endian.h>
#include <string.h>

#include "header.h"

void req_header_pack(const struct dacoi_req_header *h, uint8_t out[DACOI_REQ_HEADER_SIZE]) {
	uint32_t magic = htobe32(h->magic);
	uint16_t flags = htobe16(h->flags);
	uint64_t len = htobe64(h->payload_len);

	memcpy(out + 0, &magic, 4);
	out[4] = h->version;	
	out[5] = h->cmd;
	memcpy(out + 6, &flags, 2);
	memcpy(out + 8, &len, 8);
}

void req_header_unpack(const uint8_t in[DACOI_REQ_HEADER_SIZE], struct dacoi_req_header *h) {
	uint32_t magic;
	uint16_t flags;
	uint64_t len;

	memcpy(&magic, in + 0, 4);
	h->version = in[4];
	h->cmd = in[5];
	memcpy(&flags, in + 6, 2);
	memcpy(&len, in + 8, 8);

	h->magic = be32toh(magic);
	h->flags = be16toh(flags);
	h->payload_len = be64toh(len);
}

void resp_header_pack(const struct dacoi_resp_header *h, uint8_t out[DACOI_RESP_HEADER_SIZE]) {
	uint16_t status = htobe16(h->status);
	uint64_t len = htobe64(h->payload_len);

	memcpy(out + 0, &status, 2);
	memcpy(out + 2, &len, 8);
}

void resp_header_unpack(const uint8_t in[DACOI_RESP_HEADER_SIZE], struct dacoi_resp_header *h) {
	uint16_t status;
	uint64_t len;

	memcpy(&status, in + 0, 2);
	memcpy(&len, in + 2, 8);

	h->status = be16toh(status);
	h->payload_len = be64toh(len);
}
