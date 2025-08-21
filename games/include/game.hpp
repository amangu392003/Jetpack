#ifndef GAME_HPP
#define GAME_HPP

#include <string>

class Game {
public:
    Game();
    ~Game();
    void loadMap(const std::string& map_filename);
    void startGame();
    void endGame();
    
private:
    std::string current_map;
};

#endif // GAME_HPP
