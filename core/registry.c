#include <string.h>

#include "command.h"

extern const struct dacoi_command cmd_ping, cmd_cd, cmd_pwd;

static const struct dacoi_command *const commands[] = {
	&cmd_ping,
	&cmd_cd,
	&cmd_pwd,
	NULL
};

const struct dacoi_command *command_by_id(uint8_t id) {
	for (int i = 0; commands[i]; i++) {
		if (commands[i]->local_only == 1) {
			continue;
		}
		if (commands[i]->id == id) {
			return commands[i];
		}
	}
	return NULL;
}

const struct dacoi_command *command_by_name(const char *name) {
	for (int i = 0; commands[i]; i++) {
		if (strcmp(commands[i]->name, name) == 0) {
			return commands[i];
		}
	}
	return NULL;
}
