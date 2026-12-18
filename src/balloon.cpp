#include "balloon.hpp"
#include <algorithm>
Balloon::Balloon(const Map& map, float speed, int livesOfBalloon, int damageToPlayer, int rewardToPlayer)
        : map_(map), speed_(speed), livesOfBalloon_(livesOfBalloon), 
        damageToPlayer_(damageToPlayer), rewardToPlayer_(rewardToPlayer){
    auto startPos = map.getStartPosition();
    gridPosition_ = startPos;
    position_ = {static_cast<float>(startPos.first), static_cast<float>(startPos.second)};
    previousGridPosition_ = {-1, -1};
    hasReachedEnd_ = false;
    frozen_ = false;
    freezeTimer_ = 0.0f;
}

void Balloon::update(float deltaTime){
    if (!isAlive() || hasReachedEnd_) {
        return;
    }
    
    if (deltaTime <= 0) return;
    if (frozen_) {
        const float frozenTime = std::min(deltaTime, freezeTimer_);
        freezeTimer_ -= frozenTime;
        deltaTime -= frozenTime;
        if (freezeTimer_ <= 0) {
            frozen_ = false;
            freezeTimer_ = 0;
        }
    }

    float remaining = speed_ * deltaTime;
    while (remaining > 0 && !hasReachedEnd_) {
        if (gridPosition_ == map_.getFinishPosition()) {
            hasReachedEnd_ = true;
            break;
        }
        const auto next = map_.getNextPosition(gridPosition_.first, gridPosition_.second,
                                               previousGridPosition_.first, previousGridPosition_.second);
        const float dx = next.first - position_.first;
        const float dy = next.second - position_.second;
        const float distance = std::hypot(dx, dy);
        if (distance <= remaining) {
            previousGridPosition_ = gridPosition_;
            gridPosition_ = next;
            position_ = {static_cast<float>(next.first), static_cast<float>(next.second)};
            remaining -= distance;
            hasReachedEnd_ = (gridPosition_ == map_.getFinishPosition());
        } else {
            position_.first += dx / distance * remaining;
            position_.second += dy / distance * remaining;
            remaining = 0;
        }
        sprite_.setPosition(position_.first, position_.second);
    }
}


vector<shared_ptr<Balloon>> PregnantBalloon::onDestroy() {
    vector<shared_ptr<Balloon>> children;
    constexpr float spacing = 0.3f;
    for (int i = 0; i < 2; ++i) {
        auto babyBalloon = make_shared<NormalBalloon>(map_);
        float dx = (i == 0 ?  spacing : -spacing);
        float dy = (i == 0 ? -spacing :  spacing);
        babyBalloon->setPosition(
            position_.first  + dx,
            position_.second + dy
        );
        babyBalloon->setGridPosition(
            gridPosition_.first,
            gridPosition_.second
        );
        babyBalloon->setPreviousGridPosition(
            previousGridPosition_.first,
            previousGridPosition_.second
        );
        children.push_back(babyBalloon);
    }
    
    return children;
}

void Balloon::setPosition(float x, float y) {
    position_ = {x, y};
    sprite_.setPosition(x, y);
}

void Balloon::setGridPosition(int x, int y) {
    gridPosition_ = {x, y};
}

void Balloon::setPreviousGridPosition(int x, int y) {
    previousGridPosition_ = {x, y};
}

bool Balloon::isAlive() const{
    return livesOfBalloon_ > 0;
}

bool Balloon::hasReachedEnd() const{
    return hasReachedEnd_;
}

pair<float, float> Balloon::getPosition() const{
    return position_;
}

BalloonType Balloon::getType() const{
    return type_;
}

void Balloon::takeDamage(int damage){
    livesOfBalloon_ -= damage;
}

void Balloon::freeze(float duration){
    if(duration > 0){
        frozen_ = true;
        freezeTimer_ += duration;
    }
}

vector<shared_ptr<Balloon>> Balloon::onDestroy(){
    return {};
}

int Balloon::getRewardToPlayer() const{
    return rewardToPlayer_;
}

int Balloon::getDamageToPlayer() const{
    return damageToPlayer_;
}

int Balloon::getLivesOfBalloon() const{
    return livesOfBalloon_;
}

bool Balloon::isFrozen() const{
    return frozen_;
}

NormalBalloon::NormalBalloon(const Map& map)
    : Balloon(map, NORMAL_SPEED, NORMAL_HEALTH, NORMAL_DAMAGE, NORMAL_REWARD)
{
    type_ = BalloonType::NORMAL;

    texture_.loadFromFile("assets/normal_balloon.png");
    sprite_.setTexture(texture_);
    sprite_.setPosition(position_.first, position_.second);
    sprite_.setScale(1.2f, 1.2f);
}



vector<shared_ptr<Balloon>> NormalBalloon::onDestroy() {
    return {};
}

PregnantBalloon::PregnantBalloon(const Map& map)
    : Balloon(map, PREGNANT_SPEED, PREGNANT_HEALTH, PREGNANT_DAMAGE, PREGNANT_REWARD)
{
    type_ = BalloonType::PREGNANT;
    texture_.loadFromFile("assets/pregnant_balloon.png");
    sprite_.setTexture(texture_);
    sprite_.setPosition(position_.first, position_.second);
    sprite_.setScale(1.2f, 1.2f);
}


