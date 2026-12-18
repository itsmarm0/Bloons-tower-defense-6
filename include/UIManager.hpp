#ifndef UI_MANAGER_HPP
#define UI_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "game.hpp"
#include<SFML/System.hpp>
#include <tower.hpp>

using namespace sf;
using namespace std;



class UIManager {
public:
    UIManager(RenderWindow& window, Game& game);
    ~UIManager() = default;

    void handleEvent(const Event& event);
    void render();

private:
    void renderGameUI();
    void renderTowerPanel();
    bool handleTowerPlacement(const Vector2i& mousePos);

    sf::RenderWindow& window_;
    Game& game_;
            
    bool isTowerSelected_;      
     unique_ptr<Font> font_; 
    unique_ptr<Text> scoreText_;
    unique_ptr<Text> livesText_;
    unique_ptr<Text> waveText_;
    unique_ptr<RectangleShape> towerPanel_;
    vector<RectangleShape> towerButtons_;
    vector<unique_ptr<Text>> towerCostTexts_;
    TowerType selectedTower_;
    
    std::vector<sf::Texture> previewTextures_; 

    
};

#endif
