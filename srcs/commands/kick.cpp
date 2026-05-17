/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 14:12:34 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/14 20:25:42 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "commands.hpp"

bool kick(Server* server, Client* client, const std::vector<std::string>& args)
{
    if (args.size() < 2) {
        std::string errMsg = "461 KICK :Paramètres insuffisants\r\n";
        send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
        return false;
    }

    std::string channelName = args[0];
    std::string targetNickname = args[1];

    // Concatène tous les arguments restants pour former la raison
    std::string reason = "";
    if (args.size() > 2) {
        for (size_t i = 2; i < args.size(); ++i) {
            std::string word = args[i];
            if (i == 2 && !word.empty() && word[0] == ':') {
                word = word.substr(1); // Retire le ':' initial
            }

            if (!reason.empty())
                reason += " ";
            reason += word;
        }
    }

    // Vérifie si le canal existe
    std::map<std::string, Channel>& channels = server->get_channels();
    std::map<std::string, Channel>::iterator it = channels.find(channelName);
    if (it == channels.end()) {
        std::string errMsg = ":ircserv403 " + channelName + " :Aucun canal de ce nom\r\n";
        send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
        return false;
    }

    Channel& channel = it->second;

    // Vérifie si le client est un utilisateur et opérateur du canal
    if (channel.is_an_user(client->get_fd()) && channel.is_operator(client->get_fd())) 
    {
        // Trouve le client cible
        Client* targetClient = server->find_client_by_nickname(targetNickname);
        if (targetClient == NULL || !channel.is_an_user(targetClient->get_fd())) {
            std::string errMsg = ":ircserv441 " + targetNickname + " :Cet utilisateur n'est pas dans le canal\r\n";
            send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
            return false;
        }

        // Compose le message de kick
        std::string kickMessage = ":" + client->get_nickname() + " KICK " + channelName + " " + targetNickname;
        if (!reason.empty()) {
            kickMessage += " :" + reason; // Ajoute la raison si elle est spécifiée
        }
        kickMessage += "\r\n";

        // Diffuse le message de kick à tous les utilisateurs du canal
        channel.broadcastMessage(kickMessage, targetClient->get_fd());
        std::cout << YEL << "Client (FD n°" << client->get_fd() << ") a quitté le canal " << channelName << WHI << std::endl;

        // Retire l'utilisateur du canal
        channel.removeUser(targetClient->get_fd());
        std::cout << YEL << "Client (FD n°" << targetClient->get_fd() << ") a été expulsé du canal " << channelName << " par " << client->get_nickname() << WHI << std::endl;
        return true;
    } 
    else 
    {
        std::string errMsg = "482 " + channelName + " :Vous n'êtes pas autorisé à utiliser cette commande\r\n";
        send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
        return false;
    }
}

