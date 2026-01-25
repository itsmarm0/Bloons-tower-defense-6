
#ifndef PROJECTILE_HPP
#define PROJECTILE_HPP

#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;
class Projectile {
public:
    Projectile(const Texture& texture, float startX, float startY, float targetX, float targetY);
    void update(float deltaTime);
    bool hasReachedTarget() const;
    const Sprite& getSprite() const;
    
private:
    Sprite sprite_;
    float startX_, startY_;
    float targetX_, targetY_;
    float progress_;
    float speed_;
};
#endif
