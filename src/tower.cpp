#include "tower.hpp"
#include <algorithm>

Tower::Tower(int x, int y, float range, float attackRate, int damageOfAttack, int costOfBuild){
    position_ = {x, y};
    range_ = range;
    attackRate_ = attackRate;
    attackCooldown_ = 0;
    damageOfAttack_ = damageOfAttack;
    costOfBuild_ = costOfBuild;
}

void Tower::update(float deltaTime, const vector<shared_ptr<Balloon>>& balloons){
    attackCooldown_ -= deltaTime;
    if (attackCooldown_ <= 0) {
        attack(balloons);
        attackCooldown_ = 1.0f / attackRate_;
    }
}

pair<int, int> Tower::getPosition() const{
    return position_;
}

float Tower::getRange() const{
    return range_;
}

int Tower::getCostOfBuild() const{
    return costOfBuild_;
}

TowerType Tower::getType() const{
    return type_;
}

float Tower::distanceTo(const shared_ptr<Balloon>& balloon) const{
    pair<float, float> balloonPos = balloon->getPosition();
    return sqrt(pow(position_.first - balloonPos.first, 2) + pow(position_.second - balloonPos.second, 2));
}

vector<shared_ptr<Balloon>> Tower::getBalloonsInRange(const vector<shared_ptr<Balloon>>& balloons) const{
    vector<shared_ptr<Balloon>> balloonsInRange;
    for (const auto& balloon : balloons) {
        if (distanceTo(balloon) <= range_ && balloon->isAlive() && !balloon->hasReachedEnd()) {
            balloonsInRange.push_back(balloon);
        }
    }
    return balloonsInRange;
}

NormalTower::NormalTower(int x, int y) : Tower(x, y, 2.f, 1.5f, 1, towerCost(TowerType::NORMAL)) {
    type_ = TowerType::NORMAL;
    normalTowerTex.loadFromFile("assets/normalTower.png");
    normalTower.setTexture(normalTowerTex);
    normalTower.setPosition(x, y);
    projectileTex_.loadFromFile("assets/normalprojectile.png");
}

const Sprite& NormalTower::getSprite() const {
    return normalTower;
}


void NormalTower::attack(const vector<shared_ptr<Balloon>>& balloons) {
    vector<shared_ptr<Balloon>> balloonsInRange = getBalloonsInRange(balloons);
    if (!balloonsInRange.empty()) {
        shared_ptr<Balloon> target = nullptr;
        float minDistance = numeric_limits<float>::max();
        for (const auto& balloon : balloonsInRange) {
            float distance = distanceTo(balloon);
            if (distance < minDistance) {
                minDistance = distance;
                target = balloon;
            }
        }
        if (target) {
            auto [balloonX, balloonY] = target->getPosition();
            auto [towerX, towerY] = getPosition();
            
            projectiles_.push_back(Projectile(projectileTex_, towerX, towerY, balloonX, balloonY));
            target->takeDamage(damageOfAttack_);
        }
    }
}

IceTower::  IceTower(int x, int y ): Tower(x, y, 1.8f, 1.f, 0, towerCost(TowerType::ICE)) {
    type_ = TowerType::ICE;
    freezeDuration_ = 3.0f;
    iceTowerTex.loadFromFile("assets/iceTower.png");
    iceTower.setTexture(iceTowerTex);
    iceTower.setPosition(x, y);
    projectileTex_.loadFromFile("assets/iceprojectile.png");
}


const Sprite& IceTower::getSprite() const {
    return iceTower;
}

void IceTower::attack(const vector<shared_ptr<Balloon>>& balloons){
    vector<shared_ptr<Balloon>> balloonsInRange = getBalloonsInRange(balloons);
    if (!balloonsInRange.empty()) {
        shared_ptr<Balloon> target = nullptr;
        float minDistance = numeric_limits<float>::max();
        for (const auto& balloon : balloonsInRange) {
            if (!balloon->isFrozen()) {
                float distance = distanceTo(balloon);
                if (distance < minDistance) {
                    minDistance = distance;
                    target = balloon;
                }
            }
        }
        if (target) {
            auto [balloonX, balloonY] = target->getPosition();
            auto [towerX, towerY] = getPosition();
            projectiles_.push_back(Projectile(projectileTex_, towerX, towerY, balloonX, balloonY));
            target->freeze(freezeDuration_);
        }
    }
}

BombTower::BombTower(int x, int y) : Tower(x, y, 2.50f, 0.8f, 1, towerCost(TowerType::BOMB)){
    type_ = TowerType::BOMB;
    explosionRadius_ = 60.0f;
    bombTowerTex.loadFromFile("assets/bombTower.png");
    bombTower.setTexture(bombTowerTex);
    bombTower.setPosition(x, y);
    projectileTex_.loadFromFile("assets/bombprojectile.png");

}

const Sprite& BombTower::getSprite() const {
    return bombTower;
}


void BombTower::attack(const vector<shared_ptr<Balloon>>& balloons){
    vector<shared_ptr<Balloon>> balloonsInRange = getBalloonsInRange(balloons);
    if (!balloonsInRange.empty()) {
        shared_ptr<Balloon> bestTarget = nullptr;
        int maxCount = 0;
        
        for (const auto& balloon : balloonsInRange) {
            int count = numOfBalloonsInExplosionRadius(balloon, balloons);
            if (count > maxCount) {
                maxCount = count;
                bestTarget = balloon;
            }
        }
        
        if (bestTarget) {
            auto [balloonX, balloonY] = bestTarget->getPosition();
            auto [towerX, towerY] = getPosition();
            projectiles_.push_back(Projectile(projectileTex_, towerX, towerY, balloonX, balloonY));
            for (const auto& balloon : balloons) {
                if (distanceBetweenTwoBalloons(bestTarget, balloon) <= explosionRadius_ && 
                    balloon->isAlive() && !balloon->hasReachedEnd()) {
                    balloon->takeDamage(damageOfAttack_);
                }
            }
        }
    }
}

int BombTower::numOfBalloonsInExplosionRadius(shared_ptr<Balloon> balloon, const vector<shared_ptr<Balloon>>& balloons){
    int count = 0;
    for (const auto& otherBalloon : balloons) {
        if (distanceBetweenTwoBalloons(balloon, otherBalloon) <= explosionRadius_ && 
            otherBalloon->isAlive() && !otherBalloon->hasReachedEnd()) {
            count++;
        }
    }
    return count;
}

float BombTower::distanceBetweenTwoBalloons(shared_ptr<Balloon> balloon1, shared_ptr<Balloon> balloon2){
    auto pos1 = balloon1->getPosition();
    auto pos2 = balloon2->getPosition();
    return sqrt(pow(pos1.first - pos2.first, 2) + pow(pos1.second - pos2.second, 2));
}

const std::vector<Projectile>& Tower::getProjectiles() const {
    return projectiles_;
}

void Tower::clearProjectiles() {
    projectiles_.clear();
}

void Tower::updateProjectiles(float deltaTime) {
    for (auto& projectile : projectiles_) {
        projectile.update(deltaTime);
    }
    
    projectiles_.erase(
       remove_if(projectiles_.begin(), projectiles_.end(),
            [](const Projectile& p) { return p.hasReachedTarget(); }),
        projectiles_.end());
}

