#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "protocol_io.h"

int main(void) {
    	int sv[2];
    	assert(socketpair(AF_UNIX, SOCK_STREAM, 0, sv) == 0);

    	char out[DACOI_MAX_NAME_LEN + 1];
    	size_t len;

    	assert(send_dir(sv[0], "vacanta/2026") == 0);
    	assert(recv_dir(sv[1], out, &len) == 0);
    	assert(len == 12 && strcmp(out, "vacanta/2026") == 0);

    	assert(send_dir(sv[0], "") == 0);
    	assert(recv_dir(sv[1], out, &len) == 0);
    	assert(len == 0 && out[0] == '\0');

    	close(sv[0]);
    	assert(recv_dir(sv[1], out, &len) == -1);
    	close(sv[1]);

    	puts("test_protocol_io: OK");
    	return 0;
}
