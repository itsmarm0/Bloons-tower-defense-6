#ifndef GAME_HPP
#define GAME_HPP

#include <vector>
#include <memory>
#include <string>
#include "map.hpp"
#include "tower.hpp"
#include "balloon.hpp"
#include "wave.hpp"
#include "projectile.hpp"

using namespace std;
using namespace sf;
enum class GameState {
    PLAYING,
    GAME_OVER,
    VICTORY
}; 


class Game {
public:



    Game(const Map& map);
    ~Game();
    GameState getState() const{

        return gameState_;
    }
    int getCurrentWave() const{
        return currentWave_;
    }
    void update(float deltaTime);
    bool isGameOver() const;
    bool isWin() const;
    int getScore() const;
    int getLives() const;
    void addTower(TowerType type, int x, int y);
    bool canPlaceTower(int x, int y) const;
    bool canAffordTower(TowerType type) const;
    void startNextWave();
    const Map& getMap() const;
    const vector<shared_ptr<Tower>>& getTowers() const;
    const vector<shared_ptr<Balloon>>& getBalloons() const;
    const vector<Projectile>& getProjectiles() const;
private:
    Map map_;
    bool isTowerExistsAtPosition(int x, int y) const;
    vector<shared_ptr<Tower>> towers_;
    vector<shared_ptr<Balloon>> balloons_;
    vector<Wave> waves_;
    vector<Projectile> projectiles_;
    size_t currentWave_;
    int score_;
    int lives_;
    float timeSinceLastWave_;
    bool gameOver_;
    bool gameWon_;
    GameState gameState_;
};


#endif