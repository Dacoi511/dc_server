#include <stdio.h>

#include "protocol.h"

int main(void) {
	printf("magic: 0x%08X, version %d\n", DACOI_MAGIC, DACOI_VERSION);
	return 0;
}
