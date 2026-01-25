#ifndef WAVE_HPP
#define WAVE_HPP

#include <map>
#include <string>
#include <vector>
#include <utility>
#include <memory>
#include <random>
#include <algorithm>
#include "balloon.hpp"
#include "map.hpp"
#include "WaveConfigs.hpp"
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

class Wave {
public:
    Wave(const AttackWave& config, const Map& map);
    void render(RenderWindow& window);
    void update(float deltaTime);
    bool isFinished() const;
    vector<shared_ptr<Balloon>> getSpawnedBalloons();
    shared_ptr<Balloon> spawnNextBalloon();
    float getNextSpawnTime() const;
    bool isComplete() const; 
private:
    const AttackWave& config_;
    const Map& map_;
    map<string, int> remainingEnemies_;
    vector<shared_ptr<Balloon>> spawnedBalloons_;
    float timeSinceLastSpawn_;
    float currentLaunchGap_;
    bool finished_;
    vector<string> balloonsQueue_;
    float getRandomLaunchGap() const;
};

#endif