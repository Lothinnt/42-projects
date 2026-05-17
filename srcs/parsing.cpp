/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 16:52:23 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/07/23 18:04:10 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.hpp"


static bool check_password(std::string password)
{
	// Verifie si le mot de passe est vide
	if (password.empty()) 
		return (false);

    // Parcourt le mot de passe pour vérifier les espaces
    for (std::string::iterator it = password.begin(); it != password.end(); ++it)
    {
        if (std::isspace(*it))
            return (false);
    }

	// Parcourt le mot de passe pour vérifier les caractères non imprimables
    for (std::string::iterator it = password.begin(); it != password.end(); ++it)
    {
        if (!std::isprint(*it))
            return (false);
    }

	return (true);
}


static bool check_port(std::string port)
{
	// Parcourt password si il est vide retourne false
	if (port.empty()) 
		return (false);

    for (std::string::size_type i = 0; i < port.length(); ++i)
    {
        if (!std::isdigit(port[i]))
            return false;
    }
	
	// Check si le port est est bien compris entre 1024 et 49151
	long port_number =  std::strtol(port.c_str(), NULL, 10);
	if (port_number < 1024 || port_number > 49151)
		return (false);

	return (true);
}

bool check_arguments(int argc, char **argv)
{
	if (argc != 3)
	{
		std::cerr << "Error : Usage: ./ircserv <port> <password>" << std::endl;
		return (false);
	}
	if (!check_port(argv[1]))
	{
		std::cerr << "Error : Invalid port, check the numbers. They have to be between 1024 and 49151." << std::endl;
		return (false);
	}
	if (!check_password(argv[2]))
	{
		std::cerr << "Error : Invalid password provided. \n Please check the password" << std::endl;
		return (false);
	}
	return (true);
}