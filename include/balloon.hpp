#ifndef BALLOON_HPP
#define BALLOON_HPP

#include <vector>
#include <utility>
#include <memory>
#include <cmath>
#include <limits>
#include <cstdlib>
#include "map.hpp"
#include "WaveConfigs.hpp"
#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;

enum class BalloonType {
    NORMAL,
    PREGNANT
};
class Balloon {
public:
    Balloon(const Map& map, float speed, int livesOfBalloon, int damageToPlayer, int rewardToPlayer);
    virtual ~Balloon() = default;
    void update(float deltaTime);
    bool isAlive() const;
    bool hasReachedEnd() const;
    pair<float, float> getPosition() const;
    pair<int, int> getGridPosition() const { return gridPosition_; }
    BalloonType getType() const;
    virtual void takeDamage(int damage);
    virtual void freeze(float duration);
    virtual vector<shared_ptr<Balloon>> onDestroy();
    int getRewardToPlayer() const;
    int getDamageToPlayer() const;
    int getLivesOfBalloon() const;
    void setPosition(float x, float y);
    void setGridPosition(int x, int y);
    void setPreviousGridPosition(int x, int y);
    bool isFrozen() const;
    Sprite getSprite(){

return sprite_;


    }
protected:
    BalloonType type_;
    const Map& map_;
    pair<float, float> position_;
    pair<int, int> gridPosition_;
    pair<int, int> previousGridPosition_;

    float speed_;
    int livesOfBalloon_;
    int damageToPlayer_; 
    int rewardToPlayer_;
    bool hasReachedEnd_;
    bool frozen_;
    float freezeTimer_;
    protected:
   Texture texture_;  
   Sprite sprite_; 
};

class NormalBalloon : public Balloon {
public:
    NormalBalloon(const Map& map);
    vector<shared_ptr<Balloon>> onDestroy() override;
    
};

class PregnantBalloon : public Balloon {
public:
    PregnantBalloon(const Map& map);
    vector<shared_ptr<Balloon>> onDestroy() override;
    
    

};

#endif
