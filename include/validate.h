#ifndef DACOI_VALIDATE_H
#define DACOI_VALIDATE_H

#include <stddef.h>

/// 1 if name is accpeted, 0 otherwise
int name_is_valid(const char *name, size_t len);

int path_is_valid(const char *path, size_t len);

#endif
