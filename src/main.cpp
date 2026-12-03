#include <sys/socket.h>

#include <cstdio>
#include <cstdlib>
#include <exception>

#include "kv/echo.hpp"
#include "kv/socket.hpp"

int main(int argc, char** argv) {
    int port = argc > 1 ? std::atoi(argv[1]) : 6379;
    if (port <= 0 || port > 65535) {
        std::fprintf(stderr, "usage: %s [port]\n", argv[0]);
        return 1;
    }

    kv::Fd listener;
    try {
        listener = kv::listen_tcp(static_cast<uint16_t>(port));
    } catch (const std::exception& e) {
        std::fprintf(stderr, "%s\n", e.what());
        return 1;
    }
    std::printf("listening on port %d\n", port);

    for (;;) {
        kv::Fd client(accept(listener.get(), nullptr, nullptr));
        if (!client.valid()) {
            std::perror("accept");
            continue;
        }
        kv::echo_client(client.get());
    }
}