/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quit.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:32:03 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/14 20:05:13 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "commands.hpp"
#include <iostream>
#include <unistd.h>
#include <cstring>

bool quit(Server* server, Client* client, const std::vector<std::string>& args)
{
    std::string quitMessage = "Client Quit";
    
    // Reconstituer la raison complète
    if (!args.empty())
    {
        quitMessage = "";
        for (size_t i = 0; i < args.size(); ++i)
        {
            std::string word = args[i];

            // Supprimer le ':' s'il est au début du premier mot
            if (i == 0 && !word.empty() && word[0] == ':') {
                word = word.substr(1);
            }

            if (i > 0) quitMessage += " ";
            quitMessage += word;
        }
    }


    std::string quitNotification = ":" + client->get_nickname() + "!" + client->get_username() + "@localhost QUIT :" + quitMessage + "\r\n";

    // Notifier tous les channels où le client est présent
    for (std::map<std::string, Channel>::iterator it = server->get_channels().begin(); it != server->get_channels().end(); ++it)
    {
        Channel& channel = it->second;

        if (channel.is_an_user(client->get_fd()))
        {
            channel.broadcastMessage(quitNotification, client->get_fd());
            channel.removeUser(client->get_fd());
        }
    }

    // Nettoie le client du serveur
    server->ClearClient(client->get_fd());
    std::cout << YEL << "Client (FD n°" << client->get_fd() << ") a quitté le serveur avec le message suivant : " << quitMessage << WHI << std::endl;
    return true;
}