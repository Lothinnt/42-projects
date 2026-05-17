/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mode.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 17:49:29 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/15 17:06:43 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "commands.hpp"

bool mode(Server* server, Client* client, const std::vector<std::string>& args)
{
    // Vérifier qu'il y a assez d'arguments
    if (args.size() < 2) {
        std::string errorMsg = ":ircserv 461 MODE :Pas assez de paramètres\r\n";
        send(client->get_fd(), errorMsg.c_str(), errorMsg.length(), 0);
        return false;
    }

    // Découpe les arguments
    std::string channelName = args[0];
    std::string modeString = args[1];
    
    // Vérifie si le channel existe
    std::map<std::string, Channel>& channels = server->get_channels();
    std::map<std::string, Channel>::iterator it = channels.find(channelName);
    if (it == channels.end()) {
        std::string errorMsg = ":ircserv 403 " + channelName + " :Aucun canal de ce nom\r\n";
        send(client->get_fd(), errorMsg.c_str(), errorMsg.length(), 0);
        return false;
    }

    Channel& channel = it->second;

    // Vérifie si le client est déjà dans le canal
    if (!channel.is_an_user(client->get_fd())) {
        std::string errorMsg = ":ircserv 442 " + channelName + " :Vous n'êtes pas dans ce canal\r\n";
        send(client->get_fd(), errorMsg.c_str(), errorMsg.length(), 0);
        return false;
    }

    // Vérifie si le client est opérateur
    if (!channel.is_operator(client->get_fd())) {
        std::string errorMsg = ":ircserv 482 " + channelName + " :Vous n'êtes pas opérateur du canal\r\n";
        send(client->get_fd(), errorMsg.c_str(), errorMsg.length(), 0);
        return false;
    }

    // Parser les modes multiples
    std::vector<std::pair<char, bool> > modes; // (mode, enable)
    std::vector<std::string> parameters;
    
    // Récupérer les paramètres supplémentaires
    for (size_t i = 2; i < args.size(); i++) {
        parameters.push_back(args[i]);
    }

    // Parser la chaîne de modes (ex: "+i+k+o" ou "-i-k")
    bool currentEnable = true; // true pour +, false pour -
    for (size_t i = 0; i < modeString.length(); i++) {
        char c = modeString[i];
        if (c == '+') {
            currentEnable = true;
        } else if (c == '-') {
            currentEnable = false;
        } else if (isalpha(c)) {
            modes.push_back(std::make_pair(c, currentEnable));
        }
    }

    // Traiter chaque mode individuellement
    size_t paramIndex = 0;
    for (size_t i = 0; i < modes.size(); i++) {
        char mode = modes[i].first;
        bool enable = modes[i].second;
        std::string parameter = "";
        
        // Déterminer le paramètre pour ce mode
        if (mode == 'k' || (mode == 'l' && enable) || mode == 'o' ) {
            if (paramIndex < parameters.size()) {
                parameter = parameters[paramIndex++];
            } else {
                // Erreur : paramètre manquant
                std::string errorMsg = ":ircserv 461 MODE :Le mode +" + std::string(1, mode) + " nécessite un paramètre\r\n";
                send(client->get_fd(), errorMsg.c_str(), errorMsg.length(), 0);
                continue; // Passer au mode suivant
            }
        }
        
        // Appliquer le mode
        if (channel.setMode(mode, enable, parameter, client->get_fd(), server)) {
            // Mode appliqué avec succès
            std::string modeMessage = ":" + client->get_nickname() + " MODE " + channelName + " " + (enable ? "+" : "-") + mode;
            if (!parameter.empty()) {
                modeMessage += " " + parameter;
            }
            modeMessage += "\r\n";
            std::cout << YEL << "Client (FD n°" << client->get_fd() << ") a modifié les modes sur le canal " << channelName << WHI << std::endl;
            std::cout << YEL << "Le mode activté à été le suivant :  " << (enable ? "+" : "-") << mode << WHI <<  std::endl;
            channel.broadcastMessage(modeMessage, -1);
        } else {
            std::cout << RED << "Échec de l'application du mode " << (enable ? "+" : "-") << mode << WHI << std::endl;
        }
    }
    return true;
}
