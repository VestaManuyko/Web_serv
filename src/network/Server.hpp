#ifndef SERVER_HPP
# define SERVER_HPP

#include <set>
#include <utility>
#include "ListenSock.hpp"

struct s_config 
{
	std::set<std::pair<std::string, std::string>> info;
};

class Server
{
	public:
		Server(struct s_config& info);
		~Server();

	private:
		Server();
		Server(const Server& other);
		Server& operator=(const Server& other);
		std::set<std::pair<std::string, std::string>> _location;
		std::set<ListenSock> _listenSocks;
};

#endif
