# irc-server-cpp — serveur IRC en C++98

Serveur de messagerie instantanée conforme au protocole IRC, écrit en **C++98 sans aucune bibliothèque externe**.
Il accepte un nombre quelconque de clients simultanés dans **un seul thread**, grâce au multiplexage d'entrées/sorties avec `poll()`. Un client IRC standard (irssi, HexChat) ou un simple `nc` peut s'y connecter, s'authentifier, rejoindre des canaux, échanger des messages et administrer les canaux.

Projet *ft_irc* du cursus de l'école 42.

## Compétences mises en œuvre

| Domaine | Ce que le projet démontre |
|---|---|
| Programmation réseau | Sockets BSD, TCP/IP, `socket` / `bind` / `listen` / `accept`, sockets non bloquants (`fcntl` + `O_NONBLOCK`), `SO_REUSEADDR` |
| Multiplexage d'E/S | Une seule boucle `poll()` surveille le socket d'écoute et tous les clients : pas de thread, pas de fork, jamais de blocage sur un client lent |
| Protocole texte | Framing des messages sur `\r\n`, reconstruction des commandes reçues en plusieurs morceaux (buffer par client), réponses numériques IRC (001–004, 461…) |
| Conception orientée objet | Classes `Server`, `Client`, `Channel` aux responsabilités séparées, une fonction par commande IRC |
| Robustesse système | Gestion des signaux (`SIGINT`, `SIGQUIT`, `SIGTSTP`) avec fermeture propre de tous les descripteurs, validation des arguments, compilation en `-Wall -Wextra -Werror -std=c++98` |

## Architecture

![Architecture du serveur](docs/architecture.svg)

Le schéma est éditable : ouvrir [`docs/architecture.excalidraw`](docs/architecture.excalidraw) sur [excalidraw.com](https://excalidraw.com).

### Cycle de vie d'une commande

1. `poll()` se réveille quand un descripteur est lisible.
2. Si c'est le **socket d'écoute**, `AcceptNewClient()` accepte la connexion, passe le socket en non bloquant, l'ajoute à la liste des `pollfd` et crée un `Client`.
3. Si c'est un **client**, `ReceiveNewData()` lit jusqu'à 1024 octets, les ajoute au buffer propre à ce client, puis extrait chaque ligne complète terminée par `\n` (le `\r` est retiré). Une commande envoyée en plusieurs paquets est donc reconstituée avant traitement.
4. `ParseCommand()` découpe la ligne en tokens et appelle la fonction de la commande.
5. La commande lit ou modifie l'état du serveur (clients, canaux) et répond avec `send()`, soit au client, soit en diffusion à tous les membres d'un canal.
6. Une lecture de 0 octet signifie une déconnexion : le client est retiré de tous ses canaux, un `QUIT` est diffusé, le descripteur est fermé.

### Structure du dépôt

```
include/
  server.hpp     boucle événementielle, liste des pollfd, clients et canaux
  client.hpp     état d'un client : fd, IP, nick, user, buffer de réception, authentification
  channel.hpp    membres, opérateurs, invités, modes, topic, clé, limite
  commands.hpp   prototypes des commandes IRC
  parsing.hpp    validation des arguments de la ligne de commande
  signal.hpp     gestion des signaux
srcs/
  main.cpp             point d'entrée
  server.cpp           InitServer, RunServer, AcceptNewClient, ReceiveNewData
  server_utils.cpp     recherche de clients et canaux, messages de bienvenue
  parse_command.cpp    tokenisation et dispatch des commandes
  channel.cpp          logique des canaux et des modes
  client.cpp           accesseurs du client
  parsing.cpp          vérification du port et du mot de passe
  signal.cpp           SIGINT / SIGQUIT / SIGTSTP
  commands/            une fonction par commande : pass, nick, user, join, privmsg,
                       kick, invite, topic, mode, quit
Makefile
```

## Commandes IRC prises en charge

| Commande | Rôle |
|---|---|
| `PASS <mot de passe>` | Authentification auprès du serveur |
| `NICK <pseudo>` | Choix ou changement de pseudo |
| `USER <nom> ...` | Enregistrement de l'utilisateur ; une fois PASS, NICK et USER validés, le serveur envoie les messages de bienvenue 001 à 004 |
| `JOIN #canal [clé]` | Rejoindre ou créer un canal (le créateur devient opérateur) |
| `PRIVMSG <cible> :<message>` | Message à un utilisateur ou à tous les membres d'un canal |
| `KICK #canal <pseudo>` | Éjecter un membre (opérateur uniquement) |
| `INVITE <pseudo> #canal` | Inviter un utilisateur (opérateur uniquement) |
| `TOPIC #canal [:sujet]` | Lire ou modifier le sujet du canal |
| `MODE #canal <+/-mode> [param]` | Modifier les modes du canal (opérateur uniquement) |
| `QUIT` | Se déconnecter |
| `PING` / `CAP` | Maintien de la connexion et négociation des capacités, pour la compatibilité avec les clients IRC |

### Modes de canal

| Mode | Effet |
|---|---|
| `+i` / `-i` | Canal sur invitation uniquement |
| `+t` / `-t` | Sujet modifiable par les opérateurs seulement |
| `+k <clé>` / `-k` | Mot de passe du canal |
| `+o <pseudo>` / `-o <pseudo>` | Donner ou retirer le statut d'opérateur |
| `+l <n>` / `-l` | Limite du nombre de membres |

## Compilation et lancement

```bash
make
./ircserv <port> <mot de passe>      # port entre 1024 et 49151
```

Exemple avec `nc` :

```bash
./ircserv 6667 secret

# dans un autre terminal
nc localhost 6667
PASS secret
NICK alice
USER alice 0 * :Alice
JOIN #general
PRIVMSG #general :bonjour à tous
```

Avec un client graphique (irssi, HexChat) : serveur `localhost`, port `6667`, mot de passe `secret`.

`Ctrl+C` arrête le serveur proprement : tous les descripteurs sont fermés avant la sortie.

## Choix techniques

- **Un seul `poll()` bloquant (`timeout = -1`)** : le serveur ne consomme aucun CPU en attente et reste réactif à tous les clients.
- **Un buffer par client** : un message peut arriver en plusieurs `recv()` ou plusieurs messages dans un seul ; le découpage sur `\n` garantit qu'une commande n'est traitée qu'une fois complète.
- **Aucun conteneur ni fonction hors C++98** : `std::vector`, `std::map`, `std::set` et la bibliothèque C POSIX suffisent.
- **Canaux indexés par nom** dans une `std::map`, membres indexés par descripteur : recherche directe sans parcours linéaire.
