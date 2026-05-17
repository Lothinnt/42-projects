/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_command.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 14:36:32 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/15 16:15:47 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include <server.hpp>
#include <commands.hpp>
#include "client.hpp"

void Server::ParseCommand(std::string input, int fd)
{
	// On récupère les tokens de la commande et on les stocke dans un vecteur
	std::vector<std::string> tokens;
	std::istringstream iss(input);
	std::string word;

	while (iss >> word)
		tokens.push_back(word);

	if (tokens.empty())
        return;

	//std::cout << "Input received from client (FD n°" << fd << "): " << input << std::endl;

	std::string command = tokens[0];
	std::vector<std::string> args(tokens.begin() + 1, tokens.end());

	Client* client = get_client_by_fd(fd);

	if (command == "CAP")
	{
		send(fd, "CAP * LS :\r\n", strlen("CAP * LS :\r\n"), 0);
	}
	if (command != "QUIT" && args.size() == 0)
	{
		send(fd, ":ircserv 461 : Pas assez de paramètres\r\n", strlen(":ircserv 461 : Pas assez de paramètres\r\n"), 0);
		return;
	}	
	if ((command == "PASS" && args.size() == 1))
	{
		pass(this, client, args);
	}
	else if (command == "NICK" && args.size() == 1)
	{
		nick(this, client, args);
	}
	else if (command == "USER" && (args.size() == 1 || args.size() >= 3))
	{
		user(this, client, args);
	}
	else if (command == "QUIT")
	{
		quit(this, client, args);
	}
	else if (command == "JOIN" && (args.size() == 1 || args.size() == 2))
	{
		join(this, client, args);
	}
	else if (command == "PRIVMSG" && args.size() >= 2)
	{
		privmsg(this, client, args);
	}
	else if (command == "KICK" && args.size() >= 2)
	{
		kick(this, client, args);
	}
	else if (command == "INVITE" && args.size() >= 2)
	{
		invite(this, client, args);
	}
	else if (command == "TOPIC" && args.size() >= 1)
	{
		topic(this, client, args);
	}
	else if (command == "PING" && args.size() == 1)
	{
		send(fd, (":ircserv PONG ircserv :" + args[0] + "\r\n").c_str(), 
         (":ircserv PONG ircserv :" + args[0] + "\r\n").length(), 0);
	}
	else if (command == "MODE" && args.size() >= 1)
	{
		mode(this, client, args);
	}

}
