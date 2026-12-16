#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "header.h"

int main(void)
{
	struct dacoi_req_header h = {
        	.magic = DACOI_MAGIC,
	        .version = 1,
        	.cmd = DACOI_CMD_PUSH,
	        .flags = 0x0102,
	        .payload_len = 0x1112131415161718ULL
    	};
       	uint8_t buf[DACOI_REQ_HEADER_SIZE];
	req_header_pack(&h, buf);

    	const uint8_t expected[DACOI_REQ_HEADER_SIZE] = {
        	0x44, 0x41, 0x43, 0x49,                          /* magic "DACI" */
        	0x01,                                            /* version */
        	0x02,                                            /* cmd PUSH */
       		0x01, 0x02,                                      /* flags */
        	0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18   /* payload_len */
    	};
    	assert(memcmp(buf, expected, sizeof buf) == 0);

    	struct dacoi_req_header back;
    	req_header_unpack(buf, &back);
    	assert(back.magic == h.magic);
    	assert(back.version == h.version);
    	assert(back.cmd == h.cmd);
    	assert(back.flags == h.flags);
    	assert(back.payload_len == h.payload_len);

    	struct dacoi_resp_header r = { .status = DACOI_ERROR, .payload_len = 42 };
    	uint8_t rbuf[DACOI_RESP_HEADER_SIZE];
    	resp_header_pack(&r, rbuf);

    	const uint8_t rexpected[DACOI_RESP_HEADER_SIZE] = {
        	0x00, 0x01,
        	0, 0, 0, 0, 0, 0, 0, 42
    	};
    	assert(memcmp(rbuf, rexpected, sizeof rbuf) == 0);

    	struct dacoi_resp_header rback;
    	resp_header_unpack(rbuf, &rback);
    	assert(rback.status == r.status);
    	assert(rback.payload_len == r.payload_len);

    	puts("test_header: OK");
    	return 0;
}
