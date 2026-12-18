#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "validate.h"

static int ok(const char *s) {
	return name_is_valid(s, strlen(s));
}

static int okp(const char *s) {
	return path_is_valid(s, strlen(s));
}

int main(void) {
	assert(ok("text.txt"));
	assert(ok("poza.jpg"));
	assert(ok("README"));
	assert(ok("archive.tar.gz"));
	assert(ok("spaces in name.txt"));
	assert(ok("a"));

	assert(!ok("../etc/passwd"));
	assert(!ok("a/b"));
	assert(!ok("/etc/passwd"));
	assert(!ok(".."));
	assert(!ok("."));

	assert(ok(".bashrc"));
	assert(ok(".gitignore"));
	assert(ok("..foo"));

	assert(!ok("x.tmp"));
	assert(!ok(".tmp"));
	assert(!ok(""));

	assert(!ok("a\nb"));
	assert(!ok("a\x1b[31m"));
	assert(!name_is_valid("a\0b", 3));

	char buf[300];
	memset(buf, 'a', sizeof buf);
	assert(name_is_valid(buf, 255));
	
	assert(!name_is_valid(buf, 256));
	assert(!name_is_valid(buf, 0));

	assert(okp("a"));
	assert(okp("vacanta/poza.jpg"));
	assert(okp("a/b/c/d.txt"));
	assert(okp(".config/app/.env"));

	assert(!okp(""));
	assert(!okp("/a"));
	assert(!okp("a//b"));
	assert(!okp("../a"));
	assert(!okp("a/./b"));
	assert(!okp("a/b.tmp"));
	assert(!okp("x.tmp/a"));

	assert(!path_is_valid("a\0b", 3));
	assert(!path_is_valid(buf, 256));

	assert(path_is_valid(buf, 255));

	puts("test_validate: OK");
	return 0;
}
