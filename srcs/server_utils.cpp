/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_utils.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 14:37:48 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/15 16:51:47 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <server.hpp>


Client* Server::find_client_by_nickname(const std::string& nickname)
{
    for (size_t i = 0; i < clients.size(); ++i)
    {
        if (clients[i].get_nickname() == nickname)
            return &clients[i];
    }
    return (NULL);
}

void Server::ClearClient(int fd)
{ 
	close (fd);
	for(size_t i = 0; i < opened_fds.size(); i++)
	{
		if (opened_fds[i].fd == fd)
		{
			opened_fds.erase(opened_fds.begin() + i); 
			break;
		}
	}

	for(size_t i = 0; i < clients.size(); i++)
	{
		if (clients[i].get_fd() == fd)
		{
			clients.erase(clients.begin() + i); 
			break;
		}
	}
}

void Server::CloseFds()
{
	for(size_t i = 0; i < opened_fds.size(); i++)
	{
		if (opened_fds[i].fd != ServeurSocketFd) 
		{
			std::cout << GRE << "Client (FD n°" << opened_fds[i].fd << ") Fermeture du FD et déconnexion du client" << WHI << std::endl;
			close(opened_fds[i].fd);
		}
	}
	
	if (ServeurSocketFd!= -1)
	{
		std::cout << GRE << "Server (FD n°" << ServeurSocketFd << ") Fermeture du FD" << WHI << std::endl;
		close(ServeurSocketFd);
	}
}

Client* Server::get_client_by_fd(int fd)
{
    for (size_t i = 0; i < clients.size(); ++i)
        if (clients[i].get_fd() == fd)
            return &clients[i];
    return (NULL);
}


bool Server::is_client_ready(const Client* client) const
{
    return client->get_authenticated() &&
           !client->get_nickname().empty() &&
           !client->get_username().empty();
}

void Server::send_welcome(Client* client)
{
    int fd = client->get_fd();
    std::string nickname = client->get_nickname();
    std::string username = client->get_username();
    std::string host = "localhost";
    std::string serverName = "ircserv.com";
    std::string version = "1.0";
    std::string creationDate = "2025-08-01";

    // RPL_WELCOME (001)
    std::string welcomeMsg = ":" + serverName + " 001 " + nickname + " :Welcome to the Internet Relay Network " + nickname + "!" + username + "@" + host + "\r\n";
    send(fd, welcomeMsg.c_str(), welcomeMsg.length(), 0);

    // RPL_YOURHOST (002)
    std::string yourHostMsg = ":" + serverName + " 002 " + nickname + " :Your host is " + serverName + ", running version " + version + "\r\n";
    send(fd, yourHostMsg.c_str(), yourHostMsg.length(), 0);

    // RPL_CREATED (003)
    std::string createdMsg = ":" + serverName + " 003 " + nickname + " :This server was created " + creationDate + "\r\n";
    send(fd, createdMsg.c_str(), createdMsg.length(), 0);

    // RPL_MYINFO (004)
    std::string myInfoMsg = ":" + serverName + " 004 " + nickname + " " + serverName + " " + version + "\r\n";
    send(fd, myInfoMsg.c_str(), myInfoMsg.length(), 0);

    // Logique existante
    std::cout << YEL << "Client (FD n°" << fd << ") complètement connecté" << WHI << std::endl;
    client->update_full_auth(true);
}


void Server::joinChannel(const std::string& channelName, Client* client,  const std::string& password)
{
    std::map<std::string, Channel>::iterator it = channels.find(channelName);

    if (it == channels.end()) 
    {
        // Le canal n'existe pas : on le crée
        Channel newChannel(channelName);
        newChannel.add_user(client);
        newChannel.add_operator(client->get_fd());
        channels.insert(std::make_pair(channelName, newChannel));

        std::cout << YEL << "Client (FD n°" << client->get_fd() << ") a rejoint le canal " << channelName << WHI << std::endl;

        std::string joinMsg = "Vous avez rejoint le canal " + channelName + "\r\n";
        send(client->get_fd(), joinMsg.c_str(), joinMsg.length(), 0);
    } 
    else 
    {
        Channel& channel = it->second;

        // Vérifie si le canal est en mode invitation uniquement (+i)
        if (channel.hasMode('i') && !channel.is_invited(client->get_fd()))
        {
            std::string errMsg = ":ircserv 473 " + client->get_nickname() + " " + channelName + " :Impossible de rejoindre ce canal (mode +i - invitation requise)\r\n";
            send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);

            std::cout << RED << "Client (FD n°" << client->get_fd() << ") a tenté de rejoindre le canal " << channelName << " sans invitation" << WHI << std::endl;
            return;
        }

        if (channel.hasMode('k') && channel.getKey() != password)
        {
            std::string errMsg = ":ircserv 475 " + client->get_nickname() + " " + channelName + " :Cannot join channel (incorrect password)\r\n";
            send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);

            std::cout << RED << "Client (FD n°" << client->get_fd() << ") a tenté de rejoindre le canal " << channelName << " avec un mot de passe incorrect" << WHI << std::endl;
            return;
        }

		// Vérifie si le canal a une limite d'utilisateurs et si elle est atteinte
		if (channel.hasMode('l') && channel.getUserLimit() <= channel.getUsersCount())
		{
			std::string errMsg = ":ircserv 471 " + client->get_nickname() + " " + channelName + " :Cannot join channel (user limit reached)\r\n";
			send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);

			std::cout << RED << "Client (FD n°" << client->get_fd() << ") a tenté de rejoindre le canal " << channelName << " mais la limite d'utilisateurs est atteinte" << WHI << std::endl;
			return;
		}


        // Si l'utilisateur n'est pas déjà dans le canal
        if (!channel.is_an_user(client->get_fd()))
        {
			if (channel.is_invited(client->get_fd())) {
				channel.remove_invited(client->get_fd());
				std::cout << YEL << "Client (FD n°" << client->get_fd() << ") était invité et son invitation a été supprimée après avoir rejoint le canal " << channelName << WHI << std::endl;
			}
            channel.add_user(client);

            std::cout << YEL << "Client (FD n°" << client->get_fd() << ") a rejoint le canal " << channelName << WHI << std::endl;

            std::string joinMsg = "Vous avez rejoint le canal " + channelName + "\r\n";
            send(client->get_fd(), joinMsg.c_str(), joinMsg.length(), 0);

            std::string broadcastMsg = ":" + client->get_nickname() + " a rejoint le canal " + channelName + "\r\n";
            channel.broadcastMessage(broadcastMsg, client->get_fd());
        }
        else 
        {
            // L'utilisateur est déjà dans le canal
            std::string errMsg = ":ircserv 443 " + client->get_nickname() + " " + channelName + " :Vous êtes déjà dans ce canal\r\n";
            send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
        }
    }
}


Channel* Server::find_channel_by_name(const std::string& channelName)
{
	std::map<std::string, Channel>::iterator it = channels.find(channelName);
	if (it != channels.end())
		return &it->second;
	return NULL;
}

