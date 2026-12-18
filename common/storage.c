#include <errno.h>
#include <stdio.h>
#include <sys/stat.h>

#include "protocol.h"
#include "storage.h"
#include "validate.h"

uint16_t storage_resolve_dir(const char *storage, const char *dir, size_t dir_len, char *out, size_t outsz) {
	struct stat st;
	int n;

	if (dir_len > 0 && !path_is_valid(dir, dir_len)) {
		return DACOI_BAD_NAME;
	}

	if (dir_len > 0) {
		n = snprintf(out, outsz, "%s/%s", storage, dir);
	}
	else {
		n = snprintf(out, outsz, "%s", storage);
	}

	if (n < 0 || (size_t)n >= outsz) {
		return DACOI_BAD_NAME;
	}

	if (lstat(out, &st) < 0) {
		return (errno == ENOENT || errno == ENOTDIR) ? DACOI_NOT_FOUND : DACOI_ERROR;
	}
	if (!S_ISDIR(st.st_mode)) {
		return DACOI_NOT_A_DIR;
	}

	return DACOI_OK;
}
