/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:25:47 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/12 23:13:06 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "commands.hpp"
#include <iostream>
#include <unistd.h>
#include <cstring>


bool is_valid_nickname(const std::string& nickname)
{
    // Vérifie si le pseudo est vide ou dépasse 9 caractères
    if (nickname.empty() || nickname.length() > 9)
        return (false);

    // Vérifie si le premier caractère est une lettre ou un caractère spécial autorisé
    if (!std::isalpha(nickname[0]) && nickname.find_first_of("-[]\\^{}_") != 0)
        return (false);

    // Vérifie si tous les caractères sont valides
    for (size_t i = 0; i < nickname.length(); ++i) {
        if (!std::isalnum(nickname[i]) && nickname.find_first_of("-[]\\^{}_") == std::string::npos)
            return (false);
    }
    return (true);
}

bool nick(Server* server, Client* client, const std::vector<std::string>& args)
{
	// Check si PASS a été saisi avant de changé de nickname
    if (!client->get_authenticated())
    {
        send(client->get_fd(), ":ircserv 451 :Vous devez saisir PASS avant de changer de nickname.\r\n", 
            strlen(":ircserv 451 :Vous devez saisir PASS avant de changer de nickname.\r\n"), 0);
			std::cout << RED << "Client (FD n°" << client->get_fd() << ") a tenté de changer de nickname sans être authentifié" << WHI << std::endl;
        return (false);
    }


	// PArsing du pseudo
	if (is_valid_nickname(args[0]) == false)
		send(client->get_fd(), ":ircserv error 432 : Le pseudo doit commencer par une lettre ou un caractère spécial autorisé et ne pas dépasser 9 caractères.\r\n", 
			strlen(":ircserv error 432 : Le pseudo doit commencer par une lettre ou un caractère spécial autorisé et ne pas dépasser 9 caractères.\r\n"), 0);
    
	//  Vérifié si le pseudo est déjà utilisée
	if (server->find_client_by_nickname(args[0]) != NULL)
    {
        send(client->get_fd(), ":ircserv error 433 : Nickname déjà utilisé, réessayez.\r\n", 
			strlen(":ircserv error 433 : Nickname déjà utilisé, réessayez.\r\n"), 0);
			std::cout << RED << "Client (FD n°" << client->get_fd() << ") a tenté de changer de nickname en un déjà utilisé" << WHI << std::endl;
        return (false);
    }
    
    // Définir le nickname
    client->set_nickname(args[0]);
    std::cout << YEL << "Client (FD n°" << client->get_fd() << ") NICKNAME changé en " << args[0] << WHI << std::endl;
    
    // Vérifier si le client est prêt et envoyer le message de bienvenue
    if (server->is_client_ready(client) && !client->get_full_auth())
        server->send_welcome(client);
    
    return (true);
}
