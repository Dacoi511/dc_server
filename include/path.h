#ifndef DACOI_PATH_H
#define DACOI_PATH_H

#include <stddef.h>

/// returns 0 on success, -1 otherwise
int path_resolve(const char *cwd, const char *arg, char *out, size_t outsz);

#endif
