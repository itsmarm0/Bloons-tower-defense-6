#include "UIManager.hpp"
#include <stdexcept>
#include <algorithm>



UIManager::UIManager(RenderWindow &window, Game &game)
    : window_(window),
      game_(game),
      isTowerSelected_(false),

      font_(make_unique<Font>()),
      scoreText_(make_unique<Text>()),
      livesText_(make_unique<Text>()),
      waveText_(make_unique<Text>()),

      towerPanel_(make_unique<RectangleShape>()),

      selectedTower_(TowerType::NORMAL)
{

    if (!font_->loadFromFile("assets/arial.ttf"))
    {
        throw runtime_error("Failed to load font");
    }

    scoreText_->setFont(*font_);
    livesText_->setFont(*font_);
    waveText_->setFont(*font_);
    scoreText_->setCharacterSize(24);
    livesText_->setCharacterSize(24);
    waveText_->setCharacterSize(24);

    towerPanel_->setSize(Vector2f(120, window.getSize().y - 100));
    towerPanel_->setPosition(window.getSize().x - 120, 100);
    towerPanel_->setFillColor(Color::White);

    towerButtons_.resize(3);
    towerCostTexts_.resize(3);
    previewTextures_.resize(3);
    const char* paths[] = {"assets/normalTower.png", "assets/iceTower.png", "assets/bombTower.png"};
    for (size_t i = 0; i < 3; ++i)
        if (!previewTextures_[i].loadFromFile(paths[i]))
            throw runtime_error("Failed to load tower preview");

    for (size_t i = 0; i < 3; ++i)
    {    int j;
        if(i==0)
         j= 0;
        if(i==1)
         j= -10;
        if(i==2)
        j=-20;
        towerButtons_[i].setSize(Vector2f(100, 100));
        towerButtons_[i].setPosition(window_.getSize().x - 110, 110 + i *  140.f);
        towerButtons_[i].setFillColor(Color::White);

        towerCostTexts_[i] = make_unique<Text>();
        towerCostTexts_[i]->setFont(*font_);
        towerCostTexts_[i]->setString("$" + to_string(towerCost(static_cast<TowerType>(i))));
        towerCostTexts_[i]->setCharacterSize(18);
        towerCostTexts_[i]->setPosition(window.getSize().x - 110, 220 + i * 120 -2*j);
    }
}

void UIManager::handleEvent(const Event &event)
{
    if (event.type == Event::MouseButtonPressed &&
        event.mouseButton.button == Mouse::Left)
    {

        Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);

        if (towerPanel_->getGlobalBounds().contains(mousePos.x, mousePos.y))
        {
            for (size_t i = 0; i < 3; ++i)
            {
                if (towerButtons_[i].getGlobalBounds().contains(mousePos.x, mousePos.y))
                {
                    selectedTower_ = static_cast<TowerType>(i);
                    isTowerSelected_ = true;
                    break;
                }
            }
        }
        else if (isTowerSelected_)
        {
            handleTowerPlacement(mousePos);
        }
    }
}

void UIManager::render()
{
    

    if (game_.getState() == GameState::PLAYING)
    {
        
        renderGameUI();
        renderTowerPanel();
    }
}

void UIManager::renderGameUI()
{
    RectangleShape topBar(Vector2f(window_.getSize().x, 100));
    topBar.setFillColor(Color::Black);
    window_.draw(topBar);

    scoreText_->setString("Score: " + to_string(game_.getScore()));
    scoreText_->setPosition(10, 10);
    window_.draw(*scoreText_);

    livesText_->setString("Lives: " + to_string(game_.getLives()));
    livesText_->setPosition(400, 10);
    window_.draw(*livesText_);

    waveText_->setString("Wave: " + to_string(game_.getCurrentWave() + 1));
    waveText_->setPosition(800, 10);
    window_.draw(*waveText_);
}

void UIManager::renderTowerPanel()
{
        window_.draw(*towerPanel_);
    
        
        for (size_t i = 0; i < 3; ++i) {
            Sprite towerSprite(previewTextures_[i]);
            bool canAfford = game_.canAffordTower(static_cast<TowerType>(i));
            if (!canAfford) {
                towerSprite.setColor(Color(100, 100, 100));
                towerButtons_[i].setFillColor(Color::White); 
            } else {
                
                towerButtons_[i].setFillColor(Color::White); 
            }
    
           
            Vector2f buttonPos = towerButtons_[i].getPosition();
            Vector2f buttonSize = towerButtons_[i].getSize();
            
            float scaleX = buttonSize.x * 0.9f / towerSprite.getLocalBounds().width;
            float scaleY = buttonSize.y * 0.9f / towerSprite.getLocalBounds().height;
            float scale = min(scaleX, scaleY);
            
            towerSprite.setScale(scale, scale);
            towerSprite.setPosition(
                buttonPos.x + (buttonSize.x - towerSprite.getGlobalBounds().width)/2,
                buttonPos.y + (buttonSize.y - towerSprite.getGlobalBounds().height)/2
            );
    
          
            window_.draw(towerButtons_[i]);
            window_.draw(towerSprite);
            
            if (!canAfford) {
                towerCostTexts_[i]->setFillColor(Color::Red);
            } else {
                towerCostTexts_[i]->setFillColor(Color::Black);
            }
            window_.draw(*towerCostTexts_[i]);
        }
    }


bool UIManager::handleTowerPlacement(const Vector2i &mousePos)
{
    const Map &map = game_.getMap();
    const float availableWidth = static_cast<float>(window_.getSize().x) - 120;
    const float availableHeight = static_cast<float>(window_.getSize().y) - 100;
    if (mousePos.x < 0 || mousePos.x >= availableWidth ||
        mousePos.y < 100 || mousePos.y >= availableHeight + 100 ||
        availableWidth <= 0 || availableHeight <= 0) return false;

    const int col = static_cast<int>(mousePos.x / (availableWidth / map.getWidth()));
    const int row = static_cast<int>((mousePos.y - 100) / (availableHeight / map.getHeight()));
    if (game_.canPlaceTower(row, col) && game_.canAffordTower(selectedTower_)) {
        game_.addTower(selectedTower_, row, col);
        isTowerSelected_ = false;
        return true;
    }
    return false;
}
