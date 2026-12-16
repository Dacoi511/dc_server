#ifndef DACOI_NET_UTIL_H
#define DACOI_NET_UTIL_H

#include <stddef.h>
#include <sys/types.h>

int send_all(int fd, const void *buffer, size_t n);
ssize_t recv_all(int fd, void *buffer, size_t n);

#endif
