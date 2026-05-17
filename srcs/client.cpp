/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 18:12:49 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/14 17:47:19 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "client.hpp"
#include <string>
#include <cstring>

Client::Client() {}

void Client::set_fd(int fd)
{
	this->fd = fd;
}

void Client::set_IpAdress(std::string IpAdress)
{
	this->IpAdress = IpAdress;
}

void Client::set_authenticated(bool auth) 
{
	this->isAuthentificated = auth;
}

int Client::get_fd()
{
	return (this->fd);
}

std::string Client::get_IpAdress()
{
	return (this->IpAdress);
}

bool Client::get_authenticated() const 
{ 
	return (this->isAuthentificated); 
}

void Client::set_nickname(std::string nickname)
{
	this->nickname = nickname;
}

std::string Client::get_nickname() const
{
	return (this->nickname);
}

std::string Client::get_username() const
{
	return (this->username);
}

void Client::update_full_auth(bool auth)
{
	this->full_auth = auth;
}

bool Client::get_full_auth() const
{
	return(this->full_auth);
}

void Client::set_username(std::string username) {
    this->username = username;
}

std::string& Client::getBuffer() {
	return this->inputBuffer;
}