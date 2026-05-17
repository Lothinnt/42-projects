/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   invite.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 16:49:46 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/14 17:43:14 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "commands.hpp"
#include <string>
#include <vector>
#include <map>

#include "commands.hpp"
#include <string>
#include <vector>
#include <map>

bool invite(Server* server, Client* client, const std::vector<std::string>& args)
{
    // Vérifie qu'il y a suffisamment d'arguments
    if (args.size() < 2) {
        std::string errMsg = ":ircserv461 INVITE :Paramètres insuffisants\r\n";
        send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
        return false;
    }

    // Récupère le pseudonyme cible et le nom du canal
    std::string targetNickname = args[0];
    std::string channelName = args[1];

    // Vérifie si le canal existe
    std::map<std::string, Channel>& channels = server->get_channels();
    std::map<std::string, Channel>::iterator it = channels.find(channelName);
    if (it == channels.end()) {
        std::string errMsg = ":ircserv403 " + client->get_nickname() + " " + channelName + " :Ce canal n'existe pas\r\n";
        send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
        return false;
    }

    Channel& channel = it->second;

    // Vérifie si le client est membre du canal
    if (!channel.is_an_user(client->get_fd())) {
        std::string errMsg = ":ircserv442 " + client->get_nickname() + " " + channelName + " :Vous n'êtes pas dans ce canal\r\n";
        send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
        return false;
    }

    // Vérifie si le client est opérateur du canal
    if (!channel.is_operator(client->get_fd())) {
        std::string errMsg = ":ircserv482 " + client->get_nickname() + " " + channelName + " :Vous n'êtes pas opérateur du canal\r\n";
        send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
        return false;
    }

    // Recherche le client cible à inviter
    Client* targetClient = server->find_client_by_nickname(targetNickname);
    if (targetClient == NULL) {
        std::string errMsg = ":ircserv401 " + client->get_nickname() + " " + targetNickname + " :Ce pseudonyme n'existe pas\r\n";
        send(client->get_fd(), errMsg.c_str(), errMsg.length(), 0);
        return false;
    }

    // Ajoute le client cible à la liste des invités du canal
    channel.addInvited(targetClient->get_fd());

    // Envoie un message d'invitation au client cible
    std::string inviteMessage = ":" + client->get_nickname() + " INVITE " + targetNickname + " :" + channelName + "\r\n";
    send(targetClient->get_fd(), inviteMessage.c_str(), inviteMessage.length(), 0);

    // Envoie une confirmation au client émetteur
    std::string confirmMessage = ":ircserv 341 " + client->get_nickname() + " " + targetNickname + " " + channelName + " :Invitation envoyée\r\n";
    send(client->get_fd(), confirmMessage.c_str(), confirmMessage.length(), 0);

    return true;
}
