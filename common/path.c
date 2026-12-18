#include <string.h>

#include "path.h"

static int add_components(const char *s, char *out, size_t outsz, size_t *len) {
	const char *p = s;

	while (*p) {
		while (*p == '/') {
			p++;
		}
		if (!*p) {
			break;
		}
		
		const char *end = p;
		while (*end && *end != '/') {
			end++;
		}
		size_t clen = (size_t)(end - p);

		if (clen == 1 && p[0] == '.') {
			// do nothing
		}
		else if (clen == 2 && p[0] == '.' && p[1] == '.') {
			if (*len == 0) {
				return -1;
			}
			while (*len > 0 && out[*len - 1] != '/') {
				(*len)--;
			}
			if (*len > 0) {
				(*len)--;
			}
		}
		else {
			size_t need = *len + (*len ? 1 : 0) + clen + 1;
			if (need > outsz) {
				return -1;
			}
			if (*len) {
				out[(*len)++] = '/';
			}
			memcpy(out + *len, p, clen);
			*len += clen;
		}
		p = end;
	}
	out[*len] = '\0';
	return 0;
}

int path_resolve(const char *cwd, const char *arg, char *out, size_t outsz) {
	size_t len = 0;

	if  (outsz == 0) {
		return -1;
	}
	out[0] = '\0';

	if (arg[0] != '/' && add_components(cwd, out, outsz, &len) < 0) {
		return -1;
	}

	return add_components(arg, out, outsz, &len);
}
