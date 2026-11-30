#include "extensions/EnemyManager.h"

#include <iostream>

#ifndef LUA_RPG_EXTENSIONS_DIR
#define LUA_RPG_EXTENSIONS_DIR "extensions"
#endif

namespace {
std::string scriptPath(const std::string& fileName) {
    return std::string(LUA_RPG_EXTENSIONS_DIR) + "/" + fileName;
}
}

EnemyManager::EnemyManager(LuaEngine& lua)
    : lua_(lua) {
}

bool EnemyManager::loadEnemy(const std::string& id, const std::string& fileName) {
    const std::string path = scriptPath(fileName);
    std::string name;
    int health = 0;

    if (!lua_.loadEnemyExtension(id, path, name, health)) {
        std::cerr << "[ENEMIES] Failed to load " << fileName << '\n';
        return false;
    }

    enemies_.emplace_back(id, name, health, path);
    return true;
}

bool EnemyManager::loadEnemies() {
    enemies_.clear();

    loadEnemy("goblin", "goblin.lua");
    loadEnemy("skeleton", "skeleton.lua");
    loadEnemy("dragon", "dragon.lua");

    return !enemies_.empty();
}

bool EnemyManager::reloadBehavior(const Enemy& enemy) {
    return lua_.reloadEnemyExtension(enemy.getId(), enemy.getScriptPath());
}

const std::vector<Enemy>& EnemyManager::getEnemies() const {
    return enemies_;
}

std::vector<Enemy>& EnemyManager::getEnemies() {
    return enemies_;
}
