#include "ListenSock.hpp"
#include <cerrno>
#include <cstring>
#include <netdb.h>
#include <stdexcept>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

ListenSock::ListenSock(const std::pair<std::string, std::string>& info)
  : _fd(-1), _interface(info.first), _port(info.second) {
}

ListenSock::~ListenSock() {
    if (_fd != -1)
        close(_fd);
}

void ListenSock::build() {
    struct addrinfo hints;
    struct addrinfo* res;
    int err = 0, reuse = 1, fd = -1, index = -1;
    const char* interface = _interface.empty() ? NULL : _interface.c_str();
    const char* errfunc[3] = { "socket", "setsockopt", "bind" };

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;
    hints.ai_protocol = 0;

    err = getaddrinfo(interface, _port.c_str(), &hints, &res);
    if (err)
        throw std::runtime_error(_interface + ":" + _port + "; getaddrinfo():" + gai_strerror(err));

    while (1) {
        fd = socket(res->ai_family, res->ai_socktype | SOCK_NONBLOCK | SOCK_CLOEXEC, res->ai_protocol);
        if (fd == -1) {
            index = 0;
            break;
        }
        if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(int)) < 0) {
            index = 1;
            break;
        }
        if (bind(fd, res->ai_addr, res->ai_addrlen) != 0)
            index = 2;
        break;
    }
    err = errno;
    freeaddrinfo(res);
    if (index > -1) {
        close(fd);
        throw std::runtime_error(_interface + ":" + _port + "; " + errfunc[index] + ":" + strerror(err));
    }
    if (listen(fd, LISTEN_BACKLOG) != 0) {
        err = errno;
        close(fd);
        throw std::runtime_error(_interface + ":" + _port + "; listen():" + strerror(err));
    }
    _fd = fd;
}

// void ListenSock::build() {
//     struct addrinfo hints;
//     struct addrinfo *res, *rp;
//     int err = 0, index = 0, reuse = 1, fd = -1;
//     const char* interface = _interface.empty() ? NULL : _interface.c_str();
//     const char* errfunc[3] = { "socket", "setsockopt", "bind" };
//
//     memset(&hints, 0, sizeof(hints));
//     hints.ai_family = AF_UNSPEC;
//     hints.ai_socktype = SOCK_STREAM;
//     hints.ai_flags = AI_PASSIVE;
//     hints.ai_protocol = 0;
//
//     err = getaddrinfo(interface, _port.c_str(), &hints, &res);
//     if (err)
//         throw std::runtime_error(_interface + ":" + _port + ";getaddrinfo:" + gai_strerror(err));
//
//     for (rp = res; rp != NULL; rp = rp->ai_next) {
//         fd = socket(rp->ai_family, rp->ai_socktype | SOCK_NONBLOCK | SOCK_CLOEXEC, rp->ai_protocol);
//         if (fd == -1) {
//             err = errno;
//             index = 0;
//             continue;
//         }
//         if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(int)) < 0) {
//             err = errno;
//             index = 1;
//             close(fd);
//             continue;
//         }
//         if (bind(fd, rp->ai_addr, rp->ai_addrlen) == 0)
//             break;
//         else {
//             err = errno;
//             index = 2;
//         }
//         close(fd);
//     }
//     freeaddrinfo(res);
//     if (rp == NULL)
//         throw std::runtime_error(_interface + ":" + _port + ";" + errfunc[index] + ":" + strerror(err));
//     if (listen(fd, LISTEN_BACKLOG) != 0) {
//         err = errno;
//         close(fd);
//         throw std::runtime_error(_interface + ":" + _port + ";listen:" + strerror(err));
//     }
//     _fd = fd;
// }
//