/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 20:00:00 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/12 10:50:33 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include "server.hpp"
#include "client.hpp"
#include <vector>
#include <string>
#include <ctime>
#include <sstream> 
#include <map>
#include <cstdio>
#include <cstring>  

bool pass(Server* server, Client* client, const std::vector<std::string>& args);
bool nick(Server* server, Client* client, const std::vector<std::string>& args);
bool user(Server* server, Client* client, const std::vector<std::string>& args);
bool join(Server* server, Client* client, const std::vector<std::string>& args);
bool quit(Server* server, Client* client, const std::vector<std::string>& args);
bool mode(Server* server, Client* client, const std::vector<std::string>& args);
bool cap(Server* server, Client* client, const std::vector<std::string>& args);
bool privmsg(Server* server, Client* client, const std::vector<std::string>& args);
bool kick(Server* server, Client* client, const std::vector<std::string>& args);
bool invite(Server* server, Client* client, const std::vector<std::string>& args);
bool topic(Server* server, Client* client, const std::vector<std::string>& args);
bool mode(Server* server, Client* client, const std::vector<std::string>& args);



#endif