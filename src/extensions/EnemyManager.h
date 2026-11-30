#ifndef ENEMY_MANAGER_H
#define ENEMY_MANAGER_H

#include "extensions/LuaEngine.h"
#include "game/Enemy.h"

#include <string>
#include <vector>

class EnemyManager {
public:
    explicit EnemyManager(LuaEngine& lua);

    bool loadEnemies();
    bool reloadBehavior(const Enemy& enemy);
    const std::vector<Enemy>& getEnemies() const;
    std::vector<Enemy>& getEnemies();

private:
    LuaEngine& lua_;
    std::vector<Enemy> enemies_;

    bool loadEnemy(const std::string& id, const std::string& fileName);
};

#endif
