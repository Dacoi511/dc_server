#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "client_state.h"
#include "log.h"
#include "protocol.h"
#include "validate.h"

static void sanitize(const char *in, char *out, size_t outsz) {
	size_t j = 0;
	for (; *in && j + 1 < outsz; in++) {
		unsigned char c = (unsigned char)*in;
		out[j++] = (isalnum(c) || c == '.' || c == '-') ? (char)c : '_';
	}
	out[j] = '\0';
}

static int state_path(const char *host, const char *port, char *out, size_t outsz) {
	const char *home = getenv("HOME");
	char h[128], p[32];

	if (!home || !*home) {
		log_error("HOME is not set");
		return -1;
	}
	sanitize(host, h, sizeof h);
	sanitize(port, p, sizeof p);

	int n = snprintf(out, outsz, "%s/.dacoi/cwd-%s-%s", home, h, p);
	if (n < 0 || (size_t)n >= outsz) {
		log_error("state file path too long");
		return -1;
	}
	return 0;
}

int state_load_cwd(const char *host, const char *port, char *out, size_t outsz) {
	char path[PATH_MAX];
	char line[DACOI_MAX_NAME_LEN + 3];

	out[0] = '\0';
	if (state_path(host, port, path, sizeof path) < 0)
		return -1;

	FILE *f = fopen(path, "r");
	if (!f) {
		if (errno == ENOENT) {
			return 0;
		}
		log_errno("cannot open %s", path);
		return -1;
	}
	if (!fgets(line, sizeof line, f)) {
		line[0] = '\0';
	}
	fclose(f);

	line[strcspn(line, "\n")] = '\0';

	if (line[0] && (strlen(line) >= outsz || !path_is_valid(line, strlen(line)))) {
		log_error("corrupt state file %s, using root", path);
		return 0;
	}
	memcpy(out, line, strlen(line) + 1);
	return 0;
}

int state_save_cwd(const char *host, const char *port, const char *cwd) {
	char path[PATH_MAX], dir[PATH_MAX], tmp[PATH_MAX + 8];

	if (state_path(host, port, path, sizeof path) < 0)
		return -1;

	snprintf(dir, sizeof dir, "%s", path);
	*strrchr(dir, '/') = '\0';
	if (mkdir(dir, 0700) < 0 && errno != EEXIST) {
		log_errno("cannot create %s", dir);
		return -1;
	}

	snprintf(tmp, sizeof tmp, "%s.tmp", path);
	FILE *f = fopen(tmp, "w");
	if (!f) {
		log_errno("cannot write %s", tmp);
		return -1;
	}
	int bad = fprintf(f, "%s\n", cwd) < 0;
	if (fclose(f) != 0)
		bad = 1;
	if (bad) {
		log_errno("cannot write %s", tmp);
		unlink(tmp);
		return -1;
	}
	if (rename(tmp, path) < 0) {
		log_errno("cannot save %s", path);
		unlink(tmp);
		return -1;
	}
	return 0;
}
