/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   user.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:28:15 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/14 18:51:39 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "commands.hpp"
#include <iostream>
#include <unistd.h>
#include <cstring>


bool is_valid_username(const std::string& username)
{
    if (username.empty() || username.length() > 9)
        return false;

    for (std::string::size_type i = 0; i < username.length(); ++i)
    {
        char c = username[i];
        if (!((c >= 'a' && c <= 'z') ||
              (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') ||
              c == '-' || c == '_'))
        {
            return false;
        }
    }
    return true;
}

bool user(Server* server, Client* client, const std::vector<std::string>& args)
{
    // Vérifie que le client a saisi PASS avant
    if (!client->get_authenticated())
    {
        send(client->get_fd(), ":ircserv 462 :Vous devez vous authentifier avec PASS avant d'utiliser USER\r\n", 
             strlen(":ircserv 462 :Vous devez vous authentifier avec PASS avant d'utiliser USER\r\n"), 0);
        std::cout << RED << "Client (FD n°" << client->get_fd() << ") a essayé d'utiliser USER sans être authentifié" << WHI << std::endl;
        return false;
    }

    // Vérifie que le client est déjà complètement authentifié
    if (client->get_full_auth())
    {
        send(client->get_fd(), ":ircserv 462 :Vous êtes déjà authentifié\r\n", 
             strlen(":ircserv 462 :Vous êtes déjà authentifié\r\n"), 0);
        std::cout << RED << "Client (FD n°" << client->get_fd() << ") a essayé d'utiliser USER alors qu'il est déjà authentifié" << WHI << std::endl;
        return false;
    }

    // Vérifie que le client a déjà défini un nickname
    if (client->get_nickname().empty())
    {	
        send(client->get_fd(), ":ircserv 431 :No nickname given\r\n", 
             strlen(":ircserv 431 :No nickname given\r\n"), 0);
        std::cout << RED << "Client (FD n°" << client->get_fd() << ") a essayé d'utiliser USER sans avoir défini de nickname" << WHI << std::endl;
        return false;
    }

    // Vérifie que les paramètres minimums sont présents
	if (args.size() < 4)
	{
		// On envoie un message d'erreur au client : "461 USER :Pas assez de paramètres"
		send(client->get_fd(), ":ircserv 461 USER :Pas assez de paramètres\r\n",
			strlen(":ircserv 461 USER :Pas assez de paramètres\r\n"), 0);

		// On arrête l'exécution de la fonction en retournant false
		return false;
	}

    // Vérifie si le username est valide
    if (!is_valid_username(args[0]))
    {
        send(client->get_fd(), ":ircserv 432 :Username invalide (doit être 1-9 caractères alphanumériques, - ou _)\r\n",
             strlen(":ircserv 432 :Username invalide (doit être 1-9 caractères alphanumériques, - ou _)\r\n"), 0);
        return false;
    }

    // Reconstruire le realname à partir de args[3] jusqu’à la fin
    std::string realname;
    for (std::vector<std::string>::size_type i = 3; i < args.size(); ++i)
    {
        if (i > 3)
            realname += " ";
        realname += args[i];
    }

    // Enlever les deux-points si présents au début
    if (!realname.empty() && realname[0] == ':')
        realname = realname.substr(1);

    // Appliquer les infos
    client->set_username(realname);

    std::cout << YEL << "Client (FD n°" << client->get_fd() << ") USER défini avec le username :" << realname << WHI << std::endl;

    // Vérifier si le client est prêt
    if (server->is_client_ready(client) && !client->get_full_auth())
        server->send_welcome(client);

    return true;
}
