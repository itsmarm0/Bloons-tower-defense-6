#include "wave.hpp"

Wave::Wave(const AttackWave& config, const Map& map)
    : config_(config), map_(map), timeSinceLastSpawn_(0.0f), 
      currentLaunchGap_(0.0f), finished_(false) {
    
    remainingEnemies_ = config.enemiesCount;
    
    for (const auto& enemy : remainingEnemies_) {
        const string& type = enemy.first;
        int count = enemy.second;
        for (int i = 0; i < count; ++i) {
            balloonsQueue_.push_back(type);
        }
    }
    random_device rd;
    mt19937 g(rd());
    shuffle(balloonsQueue_.begin(), balloonsQueue_.end(), g);
    
    currentLaunchGap_ = getRandomLaunchGap();
}

void Wave::update(float deltaTime) {
    timeSinceLastSpawn_ += deltaTime;
    
    if (!balloonsQueue_.empty() && timeSinceLastSpawn_ >= currentLaunchGap_) {
        spawnNextBalloon();
        timeSinceLastSpawn_ = 0.0f;
        currentLaunchGap_ = getRandomLaunchGap();
    }
    
    if (balloonsQueue_.empty() && spawnedBalloons_.empty()) {
        finished_ = true;
    }
}

bool Wave::isFinished() const {
    return finished_;
}

vector<shared_ptr<Balloon>> Wave::getSpawnedBalloons() {
    auto balloons = spawnedBalloons_;
    spawnedBalloons_.clear();
    return balloons;
}

shared_ptr<Balloon> Wave::spawnNextBalloon() {
    if (balloonsQueue_.empty()) {
        return nullptr;
    }
    
    string type = balloonsQueue_.back();
    balloonsQueue_.pop_back();
    
    shared_ptr<Balloon> newBalloon = nullptr;
    if (type == "Normal") {
        newBalloon = make_shared<NormalBalloon>(map_);
    } else if (type == "Pregnant") {
        newBalloon = make_shared<PregnantBalloon>(map_);
    }
    
    if (newBalloon) {
        spawnedBalloons_.push_back(newBalloon);
    }
    
    return newBalloon;
}

float Wave::getNextSpawnTime() const {
    return currentLaunchGap_ - timeSinceLastSpawn_;
}

bool Wave::isComplete() const {
    return balloonsQueue_.empty();
}

float Wave::getRandomLaunchGap() const {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<float> dist(
        config_.enemyLaunchGapMs.first / 1000.0f,
        config_.enemyLaunchGapMs.second / 1000.0f
    );
    return dist(gen);
}
