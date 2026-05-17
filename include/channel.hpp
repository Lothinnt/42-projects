/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 10:39:19 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/15 16:50:05 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <string>
#include "client.hpp"
#include "server.hpp"
#include <map>
#include <set>

class Server;

class Channel {
private:
    std::string name;
    std::string key;              // mot de passe du channel (mode +k)
    size_t _userLimit;            // limite utilisateurs (mode +l)
    bool inviteOnly;              // mode +i
    bool topicRestricted;         // mode +t
   	std::map<int, Client*> users; // socket -> client
   	std::set<int> operators;      // sockets opérateurs
    std::set<int> _invited;       // sockets invités (mode +i)
    std::set<char> modes;
	std::string topic;

public:
    Channel(const std::string& name);

    // Getters
	const std::string& getTopic () const;
	const std::string& getKey() const;
	size_t getUserLimit() const;
	size_t getUsersCount() const;

    bool isTopicRestricted() const;
    bool hasMode(char mode) const;

    // Gestion des modes
	bool setMode(char mode, bool enable, const std::string& parameter, int clientFd, Server* server);


    // Gestion utilisateurs
	void add_user(Client* client);
   	void removeUser(int socket);
   	bool is_an_user(int socket) const;

    // Gestion opérateurs
    void add_operator(int fd);
    bool is_operator(int fd) const;
	void broadcastMessage(const std::string& message, int excludeFd) const;

    // Gestion invitations
	void addInvited(int fd); 
	bool is_invited(int fd) const;
	void remove_invited(int fd);

    // Gestion topic
    void setTopic(const std::string& topic);
};

#endif