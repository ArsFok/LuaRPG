#ifndef PLAYER_H
#define PLAYER_H

#include <string>

class Player {
public:
    explicit Player(std::string name);

    const std::string& getName() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getAttackPower() const;
    int getPotions() const;
    bool isAlive() const;

    void takeDamage(int damage);
    int attack() const;
    bool usePotion();

private:
    std::string name_;
    int health_;
    int maxHealth_;
    int attackPower_;
    int potions_;
};

#endif
