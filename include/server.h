#ifndef DACOI_SERVER_H
#define DACOI_SERVER_H

/// runs server, only returns on error
int server_run(const char *bind_addr, const char *port, const char *storage_dir);

#endif
