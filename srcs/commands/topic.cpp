/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   topic.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 17:00:18 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/13 13:48:12 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "commands.hpp"

bool topic(Server* serveur, Client* client, const std::vector<std::string>& args)
{
    std::string nomCanal = args[0];

    // Reconstruction du topic s'il y a plus d'un argument (topic avec espaces)
    std::string nouveauSujet = "";
    if (args.size() > 1) {
        for (size_t i = 1; i < args.size(); ++i) {
            std::string word = args[i];
            if (i == 1 && !word.empty() && word[0] == ':') {
                word = word.substr(1); 
            }

            if (!nouveauSujet.empty())
                nouveauSujet += " ";
            nouveauSujet += word;
        }
    }


    std::map<std::string, Channel>& canaux = serveur->get_channels();
    std::map<std::string, Channel>::iterator it = canaux.find(nomCanal);
    if (it == canaux.end()) {
        std::string msgErreur = ":ircserv403 " + client->get_nickname() + " " + nomCanal + " :Aucun canal de ce nom\r\n";
        send(client->get_fd(), msgErreur.c_str(), msgErreur.length(), 0);
        return false;
    }

    Channel& canal = it->second;

    if (!canal.is_an_user(client->get_fd())) {
        std::string msgErreur = ":ircserv442 " + client->get_nickname() + " " + nomCanal + " :Vous n'êtes pas dans ce canal\r\n";
        send(client->get_fd(), msgErreur.c_str(), msgErreur.length(), 0);
        return false;
    }

    if (!nouveauSujet.empty()) {
        // Vérifie si le mode +t est activé et si le client n'est pas opérateur
        if (canal.isTopicRestricted() && !canal.is_operator(client->get_fd())) {
            std::string msgErreur = ":ircserv482 " + client->get_nickname() + " " + nomCanal + " :Vous n'êtes pas autorisé à modifier le sujet du canal\r\n"; 
            send(client->get_fd(), msgErreur.c_str(), msgErreur.length(), 0);
            return false;
        }

        // Définit le nouveau sujet
        canal.setTopic(nouveauSujet);

        std::string msgTopic = ":" + client->get_nickname() + " TOPIC " + nomCanal + " :" + nouveauSujet + "\r\n";
        canal.broadcastMessage(msgTopic, -1);
    } 
    else 
    {
        std::string sujetActuel = canal.getTopic();

        std::string msgSujet = ":ircserv332 " + client->get_nickname() + " " + nomCanal + " :" + sujetActuel + "\r\n";
        send(client->get_fd(), msgSujet.c_str(), msgSujet.length(), 0);

        // Construction du timestamp en string via sprintf
        char buffer[20];
        std::time_t t = std::time(NULL);
        std::sprintf(buffer, "%ld", static_cast<long>(t));

        std::string msgInfo = ":ircserv333 " + client->get_nickname() + " " + nomCanal + " " + client->get_nickname() + " " + buffer + "\r\n";
        send(client->get_fd(), msgInfo.c_str(), msgInfo.length(), 0);
    }

    return true;
}

