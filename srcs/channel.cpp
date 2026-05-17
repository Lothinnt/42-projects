/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 15:42:09 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/15 17:11:36 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "channel.hpp"


Channel::Channel(const std::string& name)
{
	this->name = name;
	key = "";
	_userLimit = 0;
	inviteOnly = false;
	topicRestricted = false;
	topic = "";
}

void Channel::add_user(Client* client)
{
	int fd = client->get_fd();
	if (users.find(fd) == users.end()) 
		users[fd] = client;
}


void Channel::add_operator(int fd)
{
	if (operators.find(fd) == operators.end()) 
		operators.insert(fd);
}


bool Channel::is_an_user(int socket) const
{
	return (users.find(socket) != users.end());
}


void Channel::removeUser(int socket)
{
    if (users.find(socket) != users.end())
    {
        users.erase(socket);

        if (operators.find(socket) != operators.end())
            operators.erase(socket);
    }
}

void Channel::broadcastMessage(const std::string& message, int excludeFd) const
{
    for (std::map<int, Client*>::const_iterator it = users.begin(); it != users.end(); ++it)
    {
        int fd = it->first;
        if (fd != excludeFd)
            send(fd, message.c_str(), message.length(), 0);
    }
}

bool Channel::is_operator(int fd) const
{
    return operators.find(fd) != operators.end();
}

void Channel::setTopic(const std::string& newTopic)
{
    topic = newTopic;
}

const std::string& Channel::getTopic() const
{
    return topic;
}

void Channel::addInvited(int fd)
{
    _invited.insert(fd);
}
bool Channel::is_invited(int fd) const
{
    return _invited.find(fd) != _invited.end();
}

bool Channel::hasMode(char mode) const
{
    return modes.find(mode) != modes.end();
}

bool Channel::isTopicRestricted() const
{
    return topicRestricted;
}


const std::string& Channel::getKey() const
{
    return key;
}

size_t Channel::getUserLimit() const
{
    return _userLimit;
}

size_t Channel::getUsersCount() const
{
    return users.size();
}

bool Channel::setMode(char mode, bool enable, const std::string& parameter, int clientFd, Server* server)
{
	
	// Gérer la création de mode (+)
    if (enable)
	{
		// Gestion des modes activables plusieurs fois
		if (mode == 'o')
		{
			if (parameter == "")
			{
				send(clientFd, ":ircserv 461 :Le mode +o nécessite un paramètre\r\n", 
					strlen(":ircserv 461 :Le mode +o nécessite un paramètre\r\n"), 0);
				std::cout << RED << "Client (FD n°" << clientFd << ") a tenté de créer le mode +o sans paramètre" << WHI << std::endl;
				return (false);
			}
			
			Client* targetClient = server->find_client_by_nickname(parameter);
			if (targetClient == NULL)
			{
				send(clientFd, ":ircserv 401 :Aucun utilisateur avec ce pseudo\r\n", 
					strlen(":ircserv 401 :Aucun utilisateur avec ce pseudo\r\n"), 0);
				std::cout << RED << "Client (FD n°" << clientFd << ") a fourni un pseudo invalide pour le mode +o : " << parameter << WHI << std::endl;
				return false;
			}
			
			if (!is_an_user(targetClient->get_fd()))
			{
				send(clientFd, ":ircserv 441  :L'utilisateur n'est pas dans ce canal\r\n", 
					strlen(":ircserv 441 :L'utilisateur n'est pas dans ce canal\r\n"), 0);
				std::cout << RED << "Client (FD n°" << clientFd << ") a tenté de promouvoir un utilisateur non présent dans le canal" << WHI << std::endl;
				return false;
			}
			add_operator(targetClient->get_fd());
    		std::cout << YEL << "Client (FD n°" << targetClient->get_fd() << ") a été promu opérateur par le client (FD n°" << clientFd << ")" << WHI << std::endl;
		}


		else if (mode == 'l')
		{
			if (parameter == "")
			{
				send(clientFd, ":ircserv 461 :Le mode +l nécessite un paramètre\r\n", 
					strlen(":ircserv 461 :Le mode +l nécessite un paramètre\r\n"), 0);
				std::cout << RED << "Client (FD n°" << clientFd << ") a tenté de créer le mode +l sans paramètre" << WHI << std::endl;
				return (false);
			}
			
			size_t userLimit = std::atoi(parameter.c_str());
			if (userLimit == 0 || userLimit > 1000) 
			{
				send(clientFd, ":ircserv 461 :Le mode +l nécessite un paramètre positif\r\n", 
					strlen(":ircserv 461 :Le mode +l nécessite un paramètre positif\r\n"), 0);
				std::cout << RED << "Client (FD n°" << clientFd << ") a tenté de créer le mode +l avec un paramètre invalide" << WHI << std::endl;
				return (false);
			}
			_userLimit = userLimit;
			modes.insert(mode);
			std::cout << YEL << "Client (FD n°" << clientFd << ") a défini la limite d'utilisateurs du canal à " << _userLimit << WHI << std::endl;
			return (true);
		}

		// Gestion des modes activables qu'une fois
		if (modes.find(mode) != modes.end())
		{
			send(clientFd, ":ircserv 461 :Le mode est déjà activé\r\n", 
				strlen(":ircserv 461 :Le mode est déjà activé\r\n"), 0);
			std::cout << RED << "Client (FD n°" << clientFd << ") a tenté de créer le mode déja activé : " << mode << WHI << std::endl;
        	return false;
		}
        modes.insert(mode);
        if (mode == 'i')
            inviteOnly = true; 
		else if (mode == 't')
			topicRestricted = true;
		else if (mode == 'k')
		{
			if (parameter == "")
			{
				modes.erase(mode);
				send(clientFd, ":ircserv 461 :Le mode +k nécessite un paramètre\r\n", 
					strlen(":ircserv 461 :Le mode +k nécessite un paramètre\r\n"), 0);
				std::cout << RED << "Client (FD n°" << clientFd << ") a tenté de créer le mode +k sans paramètre" << WHI << std::endl;
				return (false);
			}
			key = parameter;
		}
        return true;
    } 
	

	// Gérer la supprésion du mode  (-)
	else 
	{
		if (mode == 'o')
		{
			if (parameter == "")
			{
				send(clientFd, ":ircserv 461 :Le mode -o nécessite un paramètre\r\n", 
					strlen(":ircserv 461 :Le mode +o nécessite un paramètre\r\n"), 0);
				std::cout << RED << "Client (FD n°" << clientFd << ") a tenté de créer le mode +o sans paramètre" << WHI << std::endl;
				return (false);
			}
			Client* targetClient = server->find_client_by_nickname(parameter);
			if (targetClient == NULL)
			{
				send(clientFd, ":ircserv 401 :Aucun utilisateur avec ce pseudo\r\n", 
					strlen(":ircserv 401 :Aucun utilisateur avec ce pseudo\r\n"), 0);
				std::cout << RED << "Client (FD n°" << clientFd << ") a fourni un pseudo invalide pour le mode +o : " << parameter << WHI << std::endl;
				return false;
			}
			
			if (!is_an_user(targetClient->get_fd()))
			{
				send(clientFd, ":ircserv 441  :L'utilisateur n'est pas dans ce canal\r\n", 
					strlen(":ircserv 441 :L'utilisateur n'est pas dans ce canal\r\n"), 0);
				std::cout << RED << "Client (FD n°" << clientFd << ") a tenté de promouvoir un utilisateur non présent dans le canal" << WHI << std::endl;
				return false;
			}
			operators.erase(targetClient->get_fd());
    		std::cout << YEL << "Client (FD n°" << targetClient->get_fd() << ") a été supprimé du grade opérateur par le client (FD n°" << clientFd << ")" << WHI << std::endl;
		}
		// Vérifie si le mode est déjà désactivé
        if (modes.find(mode) == modes.end())
            return false;

        // Désactive le mode
        modes.erase(mode);
		if (mode == 'l')
			_userLimit = 0;
		else if (mode == 'i')
            inviteOnly = false; 
		else if (mode == 't')
			topicRestricted = false;
		else if (mode == 'k')
			key.clear();
        return true;
    }
}


void Channel::remove_invited(int fd)
{
    if (_invited.find(fd) != _invited.end())
        _invited.erase(fd);
}