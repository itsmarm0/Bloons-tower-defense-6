#include "GameRenderer.hpp"
#include <stdexcept>
#include <algorithm>

GameRenderer::GameRenderer(RenderWindow &window, Game &game)
    : window_(window), game_(game)
{

    if (!grassTex_.loadFromFile("assets/grass.jpg") ||
        !pathTex_.loadFromFile("assets/stone.jpeg"))
    {
        throw runtime_error("Failed to load map textures");
    }
}

void GameRenderer::render()
{

    if (game_.getState() == GameState::PLAYING)
    {
        renderMap();
        renderTowers();
        renderBalloons();
        renderProjectiles();
    }

    if (game_.getState() == GameState::VICTORY)
    {
        render_wingame(window_);
    }
    else if (game_.getState() == GameState::GAME_OVER)
    {
        render_losegame(window_);
    }
}

void GameRenderer::renderMap()
{
    const Map &map = game_.getMap();
    int rows = map.getHeight();
    int cols = map.getWidth();

    float availableWidth = window_.getSize().x - 120;
    float availableHeight = window_.getSize().y - 100;

    float tileWidth = availableWidth / cols;
    float tileHeight = availableHeight / rows;

    Sprite grass(grassTex_);
    Sprite path(pathTex_);

    grass.setScale(tileWidth / grassTex_.getSize().x, tileHeight / grassTex_.getSize().y);
    path.setScale(tileWidth / pathTex_.getSize().x, tileHeight / pathTex_.getSize().y);

    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < cols; ++col)
        {
            float x = col * tileWidth;
            float y = 100 + row * tileHeight;

            if (map.getCellType(row, col) == CellType::TOWERSPOT)
            {
                grass.setPosition(x, y);
                window_.draw(grass);
            }
            else
            {
                path.setPosition(x, y);
                window_.draw(path);
            }
        }
    }
}

void GameRenderer::render_losegame(RenderWindow &window)
{
    static Font font;
    static bool fontLoaded = font.loadFromFile("assets/arial.ttf");

    if (!fontLoaded)
        return;

    Text text("You Lost! game over", font, 60);
    text.setFillColor(Color::Red);
    FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.width / 2, bounds.height / 2);
    text.setPosition(window.getSize().x / 2, window.getSize().y / 2);
    window.draw(text);
}

void GameRenderer::render_wingame(RenderWindow &window)
{
    static Font font;
    static bool fontLoaded = font.loadFromFile("assets/arial.ttf");

    if (!fontLoaded)
        return;

    Text text("You Won!", font, 60);
    text.setFillColor(Color::Green);
    FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.width / 2, bounds.height / 2);
    text.setPosition(window.getSize().x / 2, window.getSize().y / 2);
    window.draw(text);
}

void GameRenderer::renderBalloons()
{
    const auto &balloons = game_.getBalloons();
    const Map &map = game_.getMap();

    const float availableWidth = window_.getSize().x - 120;
    const float tileWidth = availableWidth / map.getWidth();
    const float tileHeight = (static_cast<float>(window_.getSize().y) - 100) / map.getHeight();

    static Texture normalTex, pregnantTex;
    static bool texturesLoaded = false;

    if (!texturesLoaded)
    {
        normalTex.loadFromFile("assets/normal_balloon.png");
        pregnantTex.loadFromFile("assets/pregnant_balloon.png");
        texturesLoaded = true;
    }

    for (const auto &balloon : balloons)
    {
        if (!balloon->isAlive())
            continue;

        auto [worldY, worldX] = balloon->getPosition();

        const float x = worldX * tileWidth + tileWidth / 2;
        const float y = 100 + worldY * tileHeight + tileHeight / 2;

        Sprite balloonSprite;
        balloonSprite.setTexture(balloon->getType() == BalloonType::NORMAL ? normalTex : pregnantTex);

        const float scale = tileWidth * 0.5f / balloonSprite.getLocalBounds().width;
        balloonSprite.setScale(scale, scale);
        balloonSprite.setOrigin(balloonSprite.getLocalBounds().width / 2, balloonSprite.getLocalBounds().height / 2);
        balloonSprite.setPosition(x, y);

        if (balloon->isFrozen())
        {
            balloonSprite.setColor(Color(100, 100, 255, 180));
        }

        window_.draw(balloonSprite);
    }
}

void GameRenderer::renderTowers()
{
    {
        const auto &towers = game_.getTowers();
        const Map &map = game_.getMap();

        float cellWidth = (static_cast<float>(window_.getSize().x) - 120) / map.getWidth();
        float cellHeight = (static_cast<float>(window_.getSize().y) - 100) / map.getHeight();

        for (const auto &tower : towers)
        {

            auto [row, col] = tower->getPosition();

            float posX = col * cellWidth + cellWidth / 2;
            float posY = 100 + row * cellHeight + cellHeight / 2;

            const Sprite *sprite = nullptr;
            switch (tower->getType())
            {
            case TowerType::NORMAL:
                sprite = &static_cast<NormalTower *>(tower.get())->getSprite();
                break;
            case TowerType::ICE:
                sprite = &static_cast<IceTower *>(tower.get())->getSprite();
                break;
            case TowerType::BOMB:
                sprite = &static_cast<BombTower *>(tower.get())->getSprite();
                break;
            }

            if (sprite)
            {

                Sprite towerSprite = *sprite;

                float scale = min(cellWidth, cellHeight) * 0.8f /
                              max(towerSprite.getLocalBounds().width,
                                  towerSprite.getLocalBounds().height);
                towerSprite.setScale(scale, scale);

                towerSprite.setOrigin(towerSprite.getLocalBounds().width / 2,
                                      towerSprite.getLocalBounds().height / 2);
                towerSprite.setPosition(posX, posY);
                float range = tower->getRange();

                range = range * ((cellWidth + cellHeight) / 2.0f);
                CircleShape circle(range);
                circle.setOrigin(range, range);
                circle.setPosition(posX, posY);

                circle.setFillColor(Color(255, 255, 255, 128));

                window_.draw(circle);
                window_.draw(towerSprite);
            }
        }
    }
}

void GameRenderer::renderProjectiles() {
    const auto& projectiles = game_.getProjectiles();
    const Map& map = game_.getMap();
    
    const float availableWidth = window_.getSize().x - 120;
    const float tileWidth = availableWidth / map.getWidth();
    const float tileHeight = (static_cast<float>(window_.getSize().y) - 100) / map.getHeight();
    
    for (const auto& projectile : projectiles) {
        
        auto pos = projectile.getSprite().getPosition();
        float screenX = (pos.y + 0.5f) * tileWidth;
        float screenY = 100 + (pos.x + 0.5f) * tileHeight;
        
        
        Sprite sprite = projectile.getSprite();
        sprite.setPosition(screenX, screenY);
        window_.draw(sprite);
    }
}

