/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:33:30 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/14 19:48:23 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "commands.hpp"
#include <iostream>
#include <unistd.h>
#include <cstring>


bool join(Server* server, Client* client, const std::vector<std::string>& args)
{
    if (!client->get_full_auth())
    {
        send(client->get_fd(), ":ircserv error 451 : Vous devez vous authentifier avant de rejoindre un channel.\r\n", strlen(":ircserv error 451 : Vous devez vous authentifier avant de rejoindre un channel.\r\n"), 0);
		std::cout << RED << "Client (FD n°" << client->get_fd() << ") a tenté de rejoindre un channel sans être authentifié" << WHI << std::endl;
        return false;
    }
    
    if (args[0].length() > 50)
    {
        send(client->get_fd(), ":ircserv error 403 : Nom de channel trop long.\r\n", strlen(":ircserv error 403 : Nom de channel trop long.\r\n"), 0);
        return false;
    }
    else if (args[0].length() < 2)
    {
        send(client->get_fd(), ":ircserv error 403 : Nom de channel trop court.\r\n", strlen(":ircserv error 403 : Nom de channel trop court.\r\n"), 0);
        return false;
    }
    else if (args[0][0] != '#')
    {
        send(client->get_fd(), ":ircserv error 403 : Nom de channel invalide.\r\n", strlen(":ircserv error 403 : Nom de channel invalide.\r\n"), 0);
        return false;
    }
    else if (args[0].find(' ') != std::string::npos)
    {
        send(client->get_fd(), ":ircserv error 403 : Nom de channel invalide.\r\n", strlen(":ircserv error 403 : Nom de channel invalide.\r\n"), 0);
        return false;
    }
    else if (args[0].find(',') != std::string::npos)
    {
        send(client->get_fd(), ":ircserv error 403 : Nom de channel invalide.\r\n", strlen(":ircserv error 403 : Nom de channel invalide.\r\n"), 0);
        return false;
    }

	std::string password = "";
	if (args.size() > 1)
		password = args[1];
    server->joinChannel(args[0], client, password);
    return true;
}