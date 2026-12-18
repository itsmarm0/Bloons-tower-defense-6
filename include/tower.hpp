#ifndef TOWER_HPP
#define TOWER_HPP

#include <utility>
#include <memory>
#include <vector>
#include <limits>
#include <cmath>
#include "balloon.hpp"
#include <SFML/Graphics.hpp>
#include <projectile.hpp>
using namespace sf;
using namespace std;

enum class TowerType {
    NORMAL,
    ICE,
    BOMB
};

inline int towerCost(TowerType type) {
    switch (type) {
        case TowerType::NORMAL: return 100;
        case TowerType::ICE: return 150;
        case TowerType::BOMB: return 200;
    }
    return -1;
}

class Tower {
public:
    Tower(int x, int y, float range, float attackRate, int damageOfAttack, int costOfBuild);
    virtual ~Tower() = default;
    void update(float deltaTime, const vector<shared_ptr<Balloon>>& balloons);
    pair<int, int> getPosition() const;
    float getRange() const;
    int getCostOfBuild() const;
    TowerType getType() const; 
    const vector<Projectile>& getProjectiles() const;
    void clearProjectiles();
    void updateProjectiles(float deltaTime);
protected:
    TowerType type_;
    pair<int, int> position_;
    float range_;
    float attackRate_;
    float attackCooldown_;
    int damageOfAttack_;
    int costOfBuild_; 
    virtual void attack(const vector<shared_ptr<Balloon>>& balloons) = 0;
    float distanceTo(const shared_ptr<Balloon>& balloon) const;
    vector<shared_ptr<Balloon>> getBalloonsInRange(const vector<shared_ptr<Balloon>>& balloons) const;
   vector<Projectile> projectiles_;
   Texture projectileTex_;
};

class NormalTower : public Tower {
public:
    NormalTower(int x, int y); 
    const Sprite& getSprite() const;
protected:
    void attack(const vector<shared_ptr<Balloon>>& balloons) override;
    
    private:
    Texture  normalTowerTex;
    Sprite normalTower;
};

class IceTower : public Tower {
public:
    IceTower(int x, int y );
    const Sprite& getSprite() const;
protected:
    void attack(const vector<shared_ptr<Balloon>>& balloons) override;
    float freezeDuration_;
private:
Texture iceTowerTex;
Sprite iceTower;
};

class BombTower : public Tower {
public:
    BombTower(int x, int y);
    const Sprite& getSprite() const;
protected:
    void attack(const vector<shared_ptr<Balloon>>& balloons) override;
    float explosionRadius_;
    int numOfBalloonsInExplosionRadius(shared_ptr<Balloon> balloon, const vector<shared_ptr<Balloon>>& balloons);
    float distanceBetweenTwoBalloons(shared_ptr<Balloon> balloon1, shared_ptr<Balloon> balloon2);
    private:
    Texture  bombTowerTex;
    Sprite bombTower;
};

#endif


