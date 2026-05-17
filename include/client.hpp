/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 18:06:53 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/14 17:38:53 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <iostream>
#include <string>
#include <cstring>


class Client 
{
	private :
	int fd;
	std::string IpAdress;
	bool isAuthentificated;
	std::string nickname;
	std::string username;
	bool full_auth;
	std::string inputBuffer;

	public :
	Client ();
	
	// Setters
	void set_fd(int fd);
	void set_IpAdress(std::string IpAdress);
	void set_authenticated(bool auth);
	void set_nickname(std::string nickname);
	void set_username(std::string username);
	void update_full_auth(bool auth); 
	
	// Getters
	int get_fd();
	std::string get_IpAdress();
    bool get_authenticated() const;
	std::string get_nickname()const;
	std::string get_username() const;;
	bool get_full_auth() const;
	std::string& getBuffer();


};

#endif
