#ifndef DACOI_STORAGE_H
#define DACOI_STORAGE_H

#include <stddef.h>
#include <stdint.h>

uint16_t storage_resolve_dir(const char *storage, const char *dir, size_t dir_len, char *out, size_t outsz);

#endif
