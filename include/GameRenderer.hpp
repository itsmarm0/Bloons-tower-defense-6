#ifndef GAME_RENDERER_HPP
#define GAME_RENDERER_HPP

#include <SFML/Graphics.hpp>
#include "game.hpp"
#include<SFML/System.hpp>

using namespace sf;
using namespace std;
class GameRenderer {
public:
    GameRenderer(RenderWindow& window, Game& game);
    void render();

private:
    void renderMap();
    void renderTowers();
    void renderBalloons();
    void render_losegame(RenderWindow &window);
    void renderVictory(RenderWindow & window_);
    void render_wingame(RenderWindow &window);
    void renderProjectiles();
    RenderWindow & window_;
    Game& game_;
    
    Texture grassTex_;
    Texture pathTex_;
};

#endif