#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include <gtest/gtest.h>

#include <string>
#include <thread>
#include <utility>

#include "kv/echo.hpp"
#include "kv/socket.hpp"

static kv::Fd connect_to(uint16_t port) {
    kv::Fd fd(socket(AF_INET, SOCK_STREAM, 0));
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    EXPECT_EQ(connect(fd.get(), reinterpret_cast<sockaddr*>(&addr), sizeof(addr)), 0);
    return fd;
}

static std::string read_exactly(int fd, size_t n) {
    std::string out(n, '\0');
    size_t got = 0;
    while (got < n) {
        ssize_t r = recv(fd, out.data() + got, n - got, 0);
        if (r <= 0) break;
        got += static_cast<size_t>(r);
    }
    out.resize(got);
    return out;
}

static std::thread serve_one(kv::Fd& listener) {
    return std::thread([&listener] {
        kv::Fd c(accept(listener.get(), nullptr, nullptr));
        kv::echo_client(c.get());
    });
}

TEST(Fd, Move) {
    kv::Fd a(socket(AF_INET, SOCK_STREAM, 0));
    int raw = a.get();
    kv::Fd b(std::move(a));
    EXPECT_FALSE(a.valid());
    EXPECT_EQ(b.get(), raw);
}

TEST(Echo, Small) {
    kv::Fd listener = kv::listen_tcp(0);
    std::thread server = serve_one(listener);

    kv::Fd client = connect_to(kv::local_port(listener.get()));
    std::string msg = "hello\n";
    EXPECT_TRUE(kv::write_all(client.get(), msg.data(), msg.size()));
    EXPECT_EQ(read_exactly(client.get(), msg.size()), msg);

    client.reset();
    server.join();
}

TEST(Echo, OneMegabyte) {
    kv::Fd listener = kv::listen_tcp(0);
    std::thread server = serve_one(listener);

    kv::Fd client = connect_to(kv::local_port(listener.get()));
    std::string msg(1 << 20, '\0');
    for (size_t i = 0; i < msg.size(); ++i) msg[i] = static_cast<char>('a' + i % 26);

    // write on another thread, otherwise both sides fill their buffers and deadlock
    std::thread writer([&] { kv::write_all(client.get(), msg.data(), msg.size()); });
    std::string echoed = read_exactly(client.get(), msg.size());
    writer.join();

    EXPECT_EQ(echoed.size(), msg.size());
    EXPECT_TRUE(echoed == msg);

    client.reset();
    server.join();
}