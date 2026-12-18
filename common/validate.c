#include <string.h>

#include "validate.h"
#include "protocol.h"

int name_is_valid(const char *name, size_t len) {
	if (len == 0 || len > DACOI_MAX_NAME_LEN) {
		return 0;
	}

	if (name[0] == '.' && len == 1) {
		return 0;
	}

	if (len == 2 && name[0] == '.' && name[1] == '.') {
		return 0;
	}

	for (size_t i = 0; i < len; i++) {
		unsigned char c = (unsigned char)name[i];
		if (c == '/' || c < 0x20 || c == 0x7F) {
			return 0;
		}
	}

	if (len >= 4 && memcmp(name + len - 4, ".tmp", 4) == 0) {
		return 0;
	}

	return 1;
}

int path_is_valid(const char *path, size_t len) {
	if (len == 0 || len > DACOI_MAX_NAME_LEN) {
		return 0;
	}

	size_t start = 0;
	for (size_t i = 0; i <= len; i++) {
		if (i == len || path[i] == '/') {
			if (!name_is_valid(path + start, i - start)) {
				return 0;
			}
			start = i + 1;
		}
	}
	return 1;
}
