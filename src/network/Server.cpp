#include "Server.hpp"
#include <iostream>
#include <stdexcept>

Server::Server(){}

Server::~Server() {
    std::vector<ListenSock*>::iterator it;

    for (it = _listenSocks.begin(); it != _listenSocks.end(); ++it) {
        delete *it;
    }
}

void Server::prepListen() {
    if (!_location.empty()) {
        std::set<std::pair<std::string, std::string> >::iterator it;
        _listenSocks.reserve(_location.size());
        for (it = _location.begin(); it != _location.end(); ++it) {
            ListenSock* tmp = new ListenSock(*it);
            try {
                tmp->build();
                _listenSocks.push_back(tmp);
            } catch (const std::runtime_error& e) {
                delete tmp;
                std::cerr << e.what() << std::endl;
            } catch (const std::exception& e) {
                delete tmp;
                throw;
            }
        }
    }
    if (_listenSocks.empty())
        throw std::runtime_error("No socket created.");
}