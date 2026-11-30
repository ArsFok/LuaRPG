#include "game/Player.h"

#include <algorithm>
#include <utility>

Player::Player(std::string name)
    : name_(std::move(name)),
      health_(100),
      maxHealth_(100),
      attackPower_(20),
      potions_(2) {
}

const std::string& Player::getName() const {
    return name_;
}

int Player::getHealth() const {
    return health_;
}

int Player::getMaxHealth() const {
    return maxHealth_;
}

int Player::getAttackPower() const {
    return attackPower_;
}

int Player::getPotions() const {
    return potions_;
}

bool Player::isAlive() const {
    return health_ > 0;
}

void Player::takeDamage(int damage) {
    if (damage > 0) {
        health_ = std::max(0, health_ - damage);
    }
}

int Player::attack() const {
    return attackPower_;
}

bool Player::usePotion() {
    if (potions_ <= 0 || health_ == maxHealth_) {
        return false;
    }

    --potions_;
    health_ = std::min(maxHealth_, health_ + 35);
    return true;
}
