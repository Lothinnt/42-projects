/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 18:23:18 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/14 18:35:00 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <server.hpp>
#include <commands.hpp>

#include <server.hpp>
#include <commands.hpp>

Server::Server() {}

Server::Server(int port, std::string password)
{
	this->port = port;
	this->password = password;
}

int Server::get_port() const
{
	return (this->port);
}

std::string Server::get_password() const
{
	return (this->password);
}

Server::~Server() {}




void Server::ReceiveNewData(int fd)
{
	char buff[1024];
	memset(buff, 0, sizeof(buff));

	ssize_t bytes = recv(fd, buff, sizeof(buff) - 1 , 0);
	buff[bytes] = '\0';  // s'assurer que buff est bien terminé par un '\0'

	//std::cout << "Received (" << bytes << " bytes): [" << buff << "]" << std::endl;

	Client* client = get_client_by_fd(fd);

	if (bytes <= 0)
	{
		if (client != NULL)
		{
			std::string quitMessage = "Client Quit";
			std::string quitNotification = ":" + client->get_nickname() + "!" + client->get_username() + "@localhost QUIT :" + quitMessage + "\r\n";

			for (std::map<std::string, Channel>::iterator it = channels.begin(); it != channels.end(); ++it)
			{
				Channel& channel = it->second;

				if (channel.is_an_user(fd))
				{
					channel.broadcastMessage(quitNotification, fd);
					channel.removeUser(fd);
				}
			}
		}

		std::cout << YEL << "Client (FD n°" << fd << ") est deconnecté" << WHI << std::endl;
		ClearClient(fd);
		close(fd);
	}
	else
	{
		buff[bytes] = '\0';

		if (client != NULL)
		{
		client->getBuffer() += std::string(buff);
       // std::cout << "Buffer client (FD " << fd << ") now contains: [" << client->getBuffer() << "]" << std::endl;
			size_t pos;
			while (true)
			{
				// Vérifier que le client existe toujours avant de continuer
				client = get_client_by_fd(fd);
				if (client == NULL)
					break; // Le client a été supprimé, arrêter la boucle

				// Obtenir la référence du buffer après avoir vérifié que le client existe
				std::string& buffer = client->getBuffer();
				pos = buffer.find('\n');
				if (pos == std::string::npos)
					break; // Plus de lignes complètes

				std::string line = buffer.substr(0, pos);
				buffer.erase(0, pos + 1);

				// Nettoyer le \r s'il est présent (comme dans \r\n)
				if (!line.empty() && line[line.size() - 1] == '\r')
					line.erase(line.size() - 1);

				// Traiter la commande complète
				ParseCommand(line, fd);
			}
		}
	}
}




void Server::AcceptNewClient()
{
	// Création d'un client et des structures
	Client New_client;
	struct sockaddr_in Client_adress; 
	struct pollfd NewPoll;
	socklen_t len = sizeof(Client_adress);
	
	// Création du file descriptor , de l'adresse IP , et du poll fd
	int incofd = accept(ServeurSocketFd,  (sockaddr *)&(Client_adress), &len);
	if (incofd == -1)
	{
		std::cerr << RED << "Error lors de l'acceptation d'un client" << WHI << std::endl;
		return; 
	}
	// Mettre le fd du client en non-bloquant
	if (fcntl(incofd, F_SETFL, O_NONBLOCK) == -1)
	{
		std::cerr << RED << "Error lors de l'utilisation de fcntl" << WHI << std::endl;
		return; 
	}

	// Remplir la structure pollfd
	NewPoll.fd = incofd;
	NewPoll.events = POLLIN;
	NewPoll.revents = 0;

	//Ajouter le pollfd à la liste des fds surveille
	opened_fds.push_back(NewPoll);

	// Completer la classe avec les infos
	New_client.set_fd(incofd);
	New_client.set_IpAdress(inet_ntoa((Client_adress.sin_addr))); 
	New_client.set_authenticated(false);
	New_client.update_full_auth(false);
	clients.push_back(New_client);
	std::cout << YEL << "Client (FD n°" << incofd << ") est connecté" << std::endl;
}

void Server::RunServer()
{
	while (g_signal == 0)
	{
		int pollResult = poll(&opened_fds[0], opened_fds.size(), -1);
		
		if (pollResult == -1 && g_signal == 0) {
			std::cerr << "Erreur dans poll()" << std::endl;
			break;
		}
		for (size_t i = 0; i < opened_fds.size(); i++)
		{
			if (opened_fds[i].revents & POLLIN)
			{
				if (opened_fds[i].fd == ServeurSocketFd)
					AcceptNewClient(); 
				else
					ReceiveNewData(opened_fds[i].fd);
			}
		}
	}
	std::cout << GRE << "Clotûre des FD en cours..." << WHI << std::endl;
	CloseFds();
	std::cerr << GRE << "Arrêt du serveur" << WHI << std::endl;
}


void Server::InitServer()
{
	struct sockaddr_in address;
	struct pollfd NewPoll;

	// Configuration de l'adresse d'écoute (struct adress)
	std::memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_port = htons(this->port);
	address.sin_addr.s_addr = INADDR_ANY; 

	// Creation du socket
	ServeurSocketFd = socket(AF_INET, SOCK_STREAM, 0);
	if(ServeurSocketFd == -1) 
		clean_and_exit("Erreur lors de l'initialisation du serveur 1");

	// Configuration du socket 
	int en = 1;
	// Reutilisation de l'adresse après un crash
	if(setsockopt(ServeurSocketFd, SOL_SOCKET, SO_REUSEADDR, &en, sizeof(en)) == -1)
		clean_and_exit("");

	// Eviter les opérations bloquantes
	if (fcntl(ServeurSocketFd, F_SETFL, O_NONBLOCK) == -1)
		clean_and_exit("Erreur lors de l'initialisation du serveur 2");

	// Liée le socket à l'adresse
	if (bind(ServeurSocketFd, (struct sockaddr *)&address, sizeof(address)) == -1)
		clean_and_exit("Erreur lors de l'initialisation du serveur 3");

	// Ecoute les connexions entrantes
	if (listen(ServeurSocketFd, SOMAXCONN) == -1) 
		clean_and_exit("Erreur lors de l'initialisation du serveur 4");

	// Ajout du socket au poll
	NewPoll.fd = ServeurSocketFd;
	NewPoll.events = POLLIN;
	NewPoll.revents = 0;
	opened_fds.push_back(NewPoll);
	
	std::cout << GRE << "Serveur (FD n°" << ServeurSocketFd << ") prêt" << WHI << std::endl;
	std::cout << GRE << "Port d'écoute : " << this->port << WHI << std::endl;
	std::cout << GRE << "Mot de passe : " << this->password << WHI << std::endl;
}


void Server::clean_and_exit(const char *msg)
{
	std::cerr << RED << msg << WHI << std::endl;
	std::cerr << RED << "Arrêt du serveur" << WHI << std::endl;
	CloseFds();
	exit(EXIT_FAILURE);
}


std::map<std::string, Channel>& Server::get_channels()
{
    return channels;
}