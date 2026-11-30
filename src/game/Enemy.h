#ifndef ENEMY_H
#define ENEMY_H

#include <string>

class Enemy {
public:
    Enemy(std::string id, std::string name, int maxHealth, std::string scriptPath);

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getScriptPath() const;
    int getHealth() const;
    int getMaxHealth() const;
    bool isAlive() const;

    void takeDamage(int damage);

private:
    std::string id_;
    std::string name_;
    int health_;
    int maxHealth_;
    std::string scriptPath_;
};

#endif
