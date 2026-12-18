#ifndef DACOI_CLIENT_STATE_H
#define DACOI_CLIENT_STATE_H

#include <stddef.h>

/// -1: error, 0 otherwise
int state_load_cwd(const char *host, const char *port, char *out, size_t outsz);

int state_save_cwd(const char *host, const char *port, const char *cwd);

#endif
