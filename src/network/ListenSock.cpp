#include "ListenSock.hpp"
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>
#include <stdexcept>
#include <stdlib.h>

ListenSock::ListenSock(const std::pair<std::string, std::string> info)
	:_fd(-1),  _interface(info.first), _port(info.second)
{
}

ListenSock::~ListenSock()
{
	if(_fd != -1)
		close(_fd);
}

void ListenSock::build()
{
	struct addrinfo hints;
	struct addrinfo *res;
	int flag, err, reuse = 1;
	char *interface = _interface.empty() ? NULL : _interface.c_str();

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;
	hints.ai_protocol = 0;

	flag = getaddrinfo(interface, _port.c_str(),&hints, &res);
	if(flag != 0)
		throw std::runtime_error(gai_strerror(flag));

	_fd = socket(res->ai_family, res->ai_socktype | SOCK_NONBLOCK | SOCK_CLOEXEC, res->ai_protocol);
	if(_fd == -1)
	{
		err = errno;
		freeaddrinfo(res);
		throw std::runtime_error(strerror(err));
	}

	if(setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(int)) < 0)
	{
		err = errno;
		freeaddrinfo(res);
		throw std::runtime_error(strerror(err));
	}

	flag = bind(_fd, res->ai_addr, res->ai_addrlen);
	if(flag != 0)
	{
		err = errno;
		freeaddrinfo(res);
		throw std::runtime_error(strerror(err));
	}

	freeaddrinfo(res);

	flag = listen(_fd, LISTEN_BACKLOG);
	if(flag != 0)
	{
		err = errno;
		freeaddrinfo(res);
		throw std::runtime_error(strerror(err));
	}
}
