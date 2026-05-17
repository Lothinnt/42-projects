/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 18:10:29 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/14 13:31:45 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP

#include <vector> 
#include <sys/socket.h> 
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <poll.h>
#include <string>
#include <stdexcept> 
#include <cstdlib> 
#include <stdbool.h>
#include <iostream>
#include <cstring>
#include <sstream>
#include <map>

#include "signal.hpp"
#include "client.hpp"
#include "channel.hpp"




#define RED "\e[1;31m" 
#define WHI "\e[0;37m"
#define GRE "\e[1;32m"
#define YEL "\e[1;33m"
#define PUR "\e[1;35m"

class Channel; 

class Server
{
private:
	int port;
	std::string password;
	int ServeurSocketFd;
	std::vector<struct pollfd> opened_fds;
	std::vector<Client> clients;
	std::map<std::string, Channel> channels;  


public:
	// Constructors 
	Server();
	Server(int port, std::string password);

	// Getters 
	int get_port() const;
	std::string get_password() const;
	std::map<std::string, Channel>& get_channels();

	// Signals
	void SignalHandler(void);
	static void SignalTreatment(int signum);

	// Server Functions
	void InitServer();
	void RunServer();
	void AcceptNewClient();
	void ReceiveNewData(int fd);
	void CloseFds();
	void ClearClient(int fd);
	void clean_and_exit(const char *msg);
	Channel* find_channel_by_name(const std::string& channelName);


	// Methods
	void ParseCommand(std::string input, int fd);
	Client* get_client_by_fd(int fd);
	Client* find_client_by_nickname(const std::string& nickname);
	bool is_client_ready(const Client* client) const;
	void send_welcome(Client* client);
	void joinChannel(const std::string& channelName, Client* client, const std::string& password);

	// Destructors
	~Server();
};


#endif

