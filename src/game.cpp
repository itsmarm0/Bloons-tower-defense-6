#include "game.hpp"
#include <algorithm>

Game::Game(const Map& map)
    : map_(map), currentWave_(-1), score_(100), lives_(10), 
      timeSinceLastWave_(0), gameOver_(false), gameWon_(false) ,  gameState_ (GameState::PLAYING){
    for (const auto& config : ATTACKING_PLAN) {
        waves_.push_back(Wave(config, map_));
    }
}

Game::~Game() {
}

void Game::update(float deltaTime) {
    if (isWin()) {
        gameState_ = GameState::VICTORY;
        return;
    }
    if(isGameOver()) {
        gameState_ = GameState::GAME_OVER;
        return;
    }

    for (auto it = balloons_.begin(); it != balloons_.end();) {
        auto balloon = *it;
        if (balloon->hasReachedEnd() && balloon->isAlive()) {
            lives_ = std::max(0, lives_ - balloon->getDamageToPlayer());
            it = balloons_.erase(it); 
            if (lives_ <= 0) {
                gameOver_ = true;
                gameState_ = GameState::GAME_OVER;
                return;
            }
            continue; 
        }
        ++it;
    }

    if (currentWave_ >= 0 && static_cast<size_t>(currentWave_) < waves_.size()) {
        waves_[currentWave_].update(deltaTime);
        timeSinceLastWave_ += deltaTime;
        
        auto newBalloons = waves_[currentWave_].getSpawnedBalloons();
        for (auto& balloon : newBalloons) {
            balloons_.push_back(balloon);
        }
        
        if (waves_[currentWave_].isFinished() && balloons_.empty()) {
            currentWave_++;
            timeSinceLastWave_ = 0.0f;
            if (static_cast<size_t>(currentWave_) >= waves_.size()) {
                gameWon_ = true;
            }
        }
    }
    else if (currentWave_ == -1) {
        timeSinceLastWave_ += deltaTime;
        if (timeSinceLastWave_ >= WAVE_LAUNCH_GAP_SECS) {
            startNextWave();
        }
    }
    
    for (auto& balloon : balloons_) {
        balloon->update(deltaTime);
    }
    
    vector<shared_ptr<Balloon>> newBalloons;
    for (auto it = balloons_.begin(); it != balloons_.end();) {
        auto balloon = *it;
        if (!balloon->isAlive()) {
            score_ += balloon->getRewardToPlayer();  
            auto children = balloon->onDestroy();
            newBalloons.insert(newBalloons.end(), children.begin(), children.end());
            it = balloons_.erase(it);
        } else {
            ++it;
        }
    }
    
    for (auto& newBalloon : newBalloons) {
        balloons_.push_back(newBalloon);
    }
    
    
    projectiles_.clear();
    
    
    for (auto& tower : towers_) {
        tower->update(deltaTime, balloons_);
        tower->updateProjectiles(deltaTime);
        
        
        const auto& towerProjectiles = tower->getProjectiles();
        projectiles_.insert(projectiles_.end(), towerProjectiles.begin(), towerProjectiles.end());
    }
}


bool Game::isGameOver() const{
    return gameOver_;
}

bool Game::isWin() const{
    return gameWon_;
}

int Game::getScore() const{
    return score_;
}

int Game::getLives() const{
    return lives_;
}

void Game::addTower(TowerType type, int x, int y){
    if (!canPlaceTower(x, y) || !canAffordTower(type))
        return;
    shared_ptr<Tower> tower;
    
    if(type == TowerType::NORMAL){
        tower = make_shared<NormalTower>(x, y);
    }else if(type == TowerType::ICE){
        tower = make_shared<IceTower>(x, y);
    }else if(type == TowerType::BOMB){
        tower = make_shared<BombTower>(x, y);
    }
    score_ -= tower->getCostOfBuild();
    towers_.push_back(move(tower));
}


bool Game::canAffordTower(TowerType type) const{
    const int cost = towerCost(type);
    return cost >= 0 && cost <= score_;
}

void Game::startNextWave(){
    if (currentWave_ == -1 && !waves_.empty()) {
        currentWave_++;
    }
}

const Map& Game::getMap() const{
    return map_;
}

const vector<shared_ptr<Tower>>& Game::getTowers() const{
    return towers_;
}

const vector<shared_ptr<Balloon>>& Game::getBalloons() const{
    return balloons_;
}

bool Game::isTowerExistsAtPosition(int x, int y) const {
    for (const auto& tower : towers_) {
        auto position = tower->getPosition();
        if (position.first == x && position.second == y) {
            return true;
        }
    }
    return false;
}

bool Game::canPlaceTower(int x, int y) const{
    if (gameState_ != GameState::PLAYING || !map_.isCellInGrid(x, y) ||
        map_.getCellType(x, y) != CellType::TOWERSPOT) {
        return false;
    }
    
    if (isTowerExistsAtPosition(x, y)) {
        return false;
    }
    
    return true;
}

const std::vector<Projectile>& Game::getProjectiles() const {
    return projectiles_;
}

