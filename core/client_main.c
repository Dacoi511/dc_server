#include <stdio.h>

#include "protocol.h"
#include "log.h"

int main(void) {
	log_info("started version %d", 1);
	log_error("test error");
	log_errno("open failed");
	return 0;
}
