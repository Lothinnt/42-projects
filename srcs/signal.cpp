/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lnjoh-tc <lnjoh-tc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 12:53:05 by lnjoh-tc          #+#    #+#             */
/*   Updated: 2025/08/11 19:33:10 by lnjoh-tc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signal.hpp"
#include "server.hpp"

volatile int g_signal = 0;

void SignalTreatment(int signum)
{
    g_signal = 128 + signum;
    switch (signum) {
        case SIGINT:
            std::cerr << PUR << "SIGINT reçu (Ctrl+C). Mise en arret du serveur..." << WHI << std::endl;
            break;
        case SIGQUIT:
            std::cerr << PUR << "SIGQUIT reçu (Ctrl+\\).Mise en arret du serveur..." << WHI << std::endl;
            break;
        case SIGTSTP:
            std::cerr << PUR << "SIGTSTP reçu (Ctrl+Z). Mise en arret du serveur..." << WHI << std::endl;
            break;
        default:
            std::cerr << PUR  << "Signal inconnu reçu : " << signum <<  ".Mise en arret du serveur..." << WHI << std::endl;
            break;
    }
}

void SignalHandler(void)
{
    signal(SIGINT, SignalTreatment);
    signal(SIGQUIT, SignalTreatment);
    signal(SIGTSTP, SignalTreatment);
}