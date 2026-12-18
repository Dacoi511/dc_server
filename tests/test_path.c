#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "path.h"

static void check(const char *cwd, const char *arg, const char *expected)
{
	char out[256];
    	int r = path_resolve(cwd, arg, out, sizeof out);
    	if (expected == NULL) {
        	assert(r == -1);
    	} 
	else {
        	assert(r == 0);
        	assert(strcmp(out, expected) == 0);
    	}
}

int main(void) {
    	check("", "a", "a");
    	check("", "a/b", "a/b");
    	check("a", "b", "a/b");
    	check("a/b", "..", "a");
    	check("a/b", "../c", "a/c");
    	check("a/b",    "../..", "");
    	check("a/b", "../../", "");
    	check("a", ".", "a");
    	check("a", "", "a");
    	check("a", "./b/./c", "a/b/c");
    	check("a/b", "/x/y", "x/y");       
    	check("a/b", "/", "");
    	check("a", "x//y", "a/x/y");

    	check("", "..", NULL);
    	check("a", "../..", NULL);
    	check("a", "/..", NULL);

    	char longarg[400];
    	memset(longarg, 'a', sizeof longarg - 1);
    	longarg[sizeof longarg - 1] = '\0';
    	check("", longarg, NULL);

    	puts("test_path: OK");
    	return 0;
}
