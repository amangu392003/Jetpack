CC = g++
CFLAGS = -Wall -Wextra -Werror -pthread
LIBS = -lsfml-graphics -lsfml-window -lsfml-system

CLIENT_DIR = client
SERVER_DIR = server
GAMES_DIR = games

CLIENT_SRC = $(CLIENT_DIR)/src/client.cpp $(CLIENT_DIR)/src/graphic.cpp $(CLIENT_DIR)/src/network.cpp
CLIENT_OBJ = $(CLIENT_SRC:.cpp=.o)
CLIENT_EXEC = jetpack_client

SERVER_SRC = $(SERVER_DIR)/src/server.cpp
SERVER_OBJ = $(SERVER_SRC:.cpp=.o)
SERVER_EXEC = jetpack_server

GAMES_SRC = $(GAMES_DIR)/src/game.cpp
GAMES_OBJ = $(GAMES_SRC:.cpp=.o)

CLIENT_INCLUDE = $(CLIENT_DIR)/include
SERVER_INCLUDE = $(SERVER_DIR)/include
GAMES_INCLUDE = $(GAMES_DIR)/include

all: $(CLIENT_EXEC) $(SERVER_EXEC)

$(CLIENT_EXEC): $(CLIENT_OBJ) $(CLIENT_DIR)/main.o
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(CLIENT_DIR)/main.o: $(CLIENT_DIR)/main.cpp
	$(CC) $(CFLAGS) -I$(CLIENT_INCLUDE) -c $< -o $@

$(CLIENT_DIR)/src/%.o: $(CLIENT_DIR)/src/%.cpp
	$(CC) $(CFLAGS) -I$(CLIENT_INCLUDE) -c $< -o $@

$(SERVER_EXEC): $(SERVER_OBJ) $(CLIENT_DIR)/src/network.o $(SERVER_DIR)/main.o
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(SERVER_DIR)/main.o: $(SERVER_DIR)/main.cpp
	$(CC) $(CFLAGS) -I$(SERVER_INCLUDE) -c $< -o $@

$(SERVER_DIR)/src/%.o: $(SERVER_DIR)/src/%.cpp
	$(CC) $(CFLAGS) -I$(SERVER_INCLUDE) -c $< -o $@

$(GAMES_DIR)/src/%.o: $(GAMES_DIR)/src/%.cpp
	$(CC) $(CFLAGS) -I$(GAMES_INCLUDE) -c $< -o $@

clean:
	rm -f $(CLIENT_OBJ) $(SERVER_OBJ) $(GAMES_OBJ) $(CLIENT_DIR)/main.o $(SERVER_DIR)/main.o

fclean: clean
	rm -f $(CLIENT_EXEC) $(SERVER_EXEC)

re: fclean all

.PHONY: all clean fclean re