#ifndef LISTENSOCK_HPP
#define LISTENSOCK_HPP

#include <string>
#include <utility>

#define LISTEN_BACKLOG 50

class ListenSock
{
    public:
        ListenSock(const std::pair<std::string, std::string>& info);
        ~ListenSock();
        void build();

    private:
        ListenSock();
        ListenSock(const ListenSock& other);
        ListenSock& operator=(const ListenSock& other);

        int _fd;
        const std::string _interface;
        const std::string _port;
};

#endif
