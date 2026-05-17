/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 16:52:03 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/08 17:22:23 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.hpp"
#include "server.hpp"
#include "signal.hpp"


int main (int argc, char **argv)
{
	if (check_arguments(argc, argv) == false)
		return (1);
	SignalHandler();
	Server server(std::atoi(argv[1]), argv[2]);
	server.InitServer();
	server.RunServer();
	return (0);
}
