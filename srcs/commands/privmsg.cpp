/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   privmsg.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:40:00 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/11 16:20:44 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "commands.hpp"

bool privmsg(Server* server, Client* client, const std::vector<std::string>& args)
{
    if (args.size() < 2) {
        std::string errMsg = ":ircserv461 PRIVMSG :Nombre de paramètres insuffisant\r\n";
        send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
        return false;
    }

    std::string target = args[0];

    // Reconstruire le message complet à partir de tous les arguments après args[0]
    std::string message;
    for (size_t i = 1; i < args.size(); ++i)
    {
        if (i == 1 && !args[i].empty() && args[i][0] == ':') {
            // Supprimer le ':' du premier mot
            message += args[i].substr(1);
        } else {
            message += " " + args[i];
        }
    }
    // Cible : un canal
    if (target[0] == '#') 
    { 
        std::map<std::string, Channel>::iterator it = server->get_channels().find(target);
        if (it == server->get_channels().end()) 
        {
            std::string errMsg = ":ircserv403 " + target + " :Aucun canal de ce nom\r\n";
            send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
            return false;
        }

        Channel& channel = it->second;

        if (!channel.is_an_user(client->get_fd())) 
        {
            std::string errMsg = ":ircserv442 " + target + " :Vous n'êtes pas dans ce canal\r\n";
            send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
            return false;
        }

        std::string broadcastMsg = ":" + client->get_nickname() + " PRIVMSG " + target + " :" + message + "\r\n";
        channel.broadcastMessage(broadcastMsg, client->get_fd());
    } 
    else // Cible : un client privé
    { 
        Client* target_client = server->find_client_by_nickname(target);
        if (!target_client) 
        {
            std::string errMsg = ":ircserv401 " + target + " :Aucun client de ce nom existe\r\n";
            send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
            return false;
        }

        std::string msg = ":" + client->get_nickname() + " PRIVMSG " + target_client->get_nickname() + " :" + message + "\r\n";
        send(target_client->get_fd(), msg.c_str(), msg.length(), 0);
    }

    return true;
}


