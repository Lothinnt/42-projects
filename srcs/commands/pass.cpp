/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:08:06 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/14 19:37:05 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "commands.hpp"
#include <iostream>
#include <unistd.h>
#include <cstring>

bool pass(Server* server, Client* client, const std::vector<std::string>& args)
{
	// Vérifie que le client a saisi pass avant
    if (client->get_authenticated())
    {
        send(client->get_fd(),  ":ircserv error 462 : Vous ne pouvez pas vous enregistrez de nouveau\r\n", strlen(":ircserv error 462 : Vous ne pouvez pas vous enregistrez de nouveau\r\n"), 0);
		std::cout << RED << "Client (FD n°" << client->get_fd() << ") est déjà enregistré" << WHI << std::endl;
        return false;
    }

    if (args[0] == server->get_password() && !client->get_authenticated())
    {
        client->set_authenticated(true);
        std::cout << YEL <<"Client (FD n°" << client->get_fd() << ") a saisi le mot de passe correct du ircserv" << std::endl;
        return true;
    } else 
    {
        send(client->get_fd(), ":ircserv error 464 : Mot de passe incorect\r\n", strlen(":ircserv error 464 : Mot de passe incorect\r\n"), 0);
        send(client->get_fd(), "Deconnexion\r\n", strlen("Deconnexion\r\n"), 0);
        std::cout << RED << "Client (FD n°" << client->get_fd() << ") a saisie le mauvais mot de passe - déconnexion du client" << WHI << std::endl;
        std::cout << RED << "Server (FD n°" << client->get_fd() << ") Fermeture du FD" << WHI << std::endl;
		server->ClearClient(client->get_fd());
        return false;
    }
}
