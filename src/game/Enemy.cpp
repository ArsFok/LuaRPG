#include "game/Enemy.h"

#include <algorithm>
#include <utility>

Enemy::Enemy(std::string id, std::string name, int maxHealth, std::string scriptPath)
    : id_(std::move(id)),
      name_(std::move(name)),
      health_(maxHealth),
      maxHealth_(maxHealth),
      scriptPath_(std::move(scriptPath)) {
}

const std::string& Enemy::getId() const {
    return id_;
}

const std::string& Enemy::getName() const {
    return name_;
}

const std::string& Enemy::getScriptPath() const {
    return scriptPath_;
}

int Enemy::getHealth() const {
    return health_;
}

int Enemy::getMaxHealth() const {
    return maxHealth_;
}

bool Enemy::isAlive() const {
    return health_ > 0;
}

void Enemy::takeDamage(int damage) {
    if (damage > 0) {
        health_ = std::max(0, health_ - damage);
    }
}
