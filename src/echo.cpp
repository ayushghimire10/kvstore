#include "kv/echo.hpp"

#include <sys/socket.h>

#include <cerrno>

#include "kv/socket.hpp"

namespace kv {

void echo_client(int fd) {
    char buf[4096];
    for (;;) {
        ssize_t n = recv(fd, buf, sizeof(buf), 0);
        if (n == 0) return;
        if (n < 0) {
            if (errno == EINTR) continue;
            return;
        }
        if (!write_all(fd, buf, static_cast<size_t>(n))) return;
    }
}

}