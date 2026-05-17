NAME = ircserv
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -Iinclude -g
SRCS = srcs/main.cpp \
	   srcs/server.cpp \
	   srcs/parsing.cpp \
	   srcs/client.cpp \
	   srcs/signal.cpp \
	   srcs/server_utils.cpp \
	   srcs/parse_command.cpp \
	   srcs/channel.cpp \
	   srcs/commands/pass.cpp \
	   srcs/commands/nick.cpp \
	   srcs/commands/user.cpp \
	   srcs/commands/join.cpp \
	   srcs/commands/quit.cpp \
	   srcs/commands/kick.cpp \
	   srcs/commands/invite.cpp \
	   srcs/commands/topic.cpp \
	   srcs/commands/mode.cpp \
	   srcs/commands/privmsg.cpp 
	   
OBJDIR = obj
OBJS = $(SRCS:srcs/%.cpp=$(OBJDIR)/%.o)

all: $(NAME)

$(OBJDIR):
	@mkdir -p $(OBJDIR)
	@mkdir -p $(OBJDIR)/commands

$(NAME): $(OBJDIR) $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJS)

$(OBJDIR)/%.o: srcs/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re