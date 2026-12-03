#pragma once
#include <cstddef>
#include <cstdint>

namespace kv {

class Fd {
public:
    Fd() = default;
    explicit Fd(int fd) : fd_(fd) {}
    ~Fd();

    Fd(Fd&& other) noexcept;
    Fd& operator=(Fd&& other) noexcept;
    Fd(const Fd&) = delete;
    Fd& operator=(const Fd&) = delete;

    int get() const { return fd_; }
    bool valid() const { return fd_ >= 0; }
    void reset(int fd = -1);

private:
    int fd_ = -1;
};

Fd listen_tcp(uint16_t port, int backlog = 128);
uint16_t local_port(int fd);
bool write_all(int fd, const char* data, size_t len);

}