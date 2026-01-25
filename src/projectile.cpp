#include "projectile.hpp"

Projectile::Projectile(const Texture& texture, float startX, float startY, float targetX, float targetY)
    : startX_(startX), startY_(startY), 
      targetX_(targetX), targetY_(targetY),
      progress_(0.0f), speed_(3.0f) {
    sprite_.setTexture(texture);
    sprite_.setOrigin(texture.getSize().x / 2.0f, texture.getSize().y / 2.0f);
    sprite_.setScale(0.5f, 0.5f);
    sprite_.setPosition(startX, startY);
}

void Projectile::update(float deltaTime) {
    progress_ += deltaTime * speed_;
    if (progress_ > 1.0f) progress_ = 1.0f;
    
    float x = startX_ + (targetX_ - startX_) * progress_;
    float y = startY_ + (targetY_ - startY_) * progress_;
    sprite_.setPosition(x, y);
}

bool Projectile::hasReachedTarget() const {
    return progress_ >= 1.0f;
}

const Sprite& Projectile::getSprite() const {
    return sprite_;
}