#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
#include <errno.h>
#include <sys/time.h>

#include "net_util.h"

#define BIG (4 * 1024 * 1024)

int main(void) {
	int sv[2];
    	assert(socketpair(AF_UNIX, SOCK_STREAM, 0, sv) == 0);

    	pid_t pid = fork();
    	assert(pid >= 0);

    	if (pid == 0) {
        	close(sv[0]);
	        unsigned char *buf = malloc(BIG);
        	for (size_t i = 0; i < BIG; i++)
         	buf[i] = (unsigned char)(i * 31);
        	assert(send_all(sv[1], buf, BIG) == 0);
        	assert(send_all(sv[1], "0123456789", 10) == 0);
        	close(sv[1]);
        	free(buf);
        	_exit(0);
    	}

    	close(sv[1]);  
        unsigned char *buf = malloc(BIG);

    
        assert(recv_all(sv[0], buf, BIG) == BIG);
        for (size_t i = 0; i < BIG; i++)
        	assert(buf[i] == (unsigned char)(i * 31));

        char small[20];
        assert(recv_all(sv[0], small, 20) == -1);

    
        assert(recv_all(sv[0], small, 1) == 0);

        free(buf);
        close(sv[0]);
        waitpid(pid, NULL, 0);

	int p[2];
	assert(socketpair(AF_UNIX, SOCK_STREAM, 0, p) == 0);
	struct timeval tv = { .tv_sec = 1, .tv_usec = 0 };
    	setsockopt(p[0], SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
    	char one;
    	assert(recv_all(p[0], &one, 1) == -1);
    	assert(errno == EAGAIN || errno == EWOULDBLOCK);
    	close(p[0]);
    	close(p[1]);

        puts("test_net_util: OK");
	return 0;
}
