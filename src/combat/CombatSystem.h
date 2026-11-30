#ifndef COMBAT_SYSTEM_H
#define COMBAT_SYSTEM_H

#include "extensions/EnemyManager.h"
#include "extensions/LuaEngine.h"
#include "game/Enemy.h"
#include "game/Player.h"
#include "ui/GameUI.h"

#include <string>

class CombatSystem {
public:
    CombatSystem(Player& player, LuaEngine& lua, EnemyManager& enemies, GameUI& ui);

    bool fight(Enemy& enemy);

private:
    Player& player_;
    LuaEngine& lua_;
    EnemyManager& enemies_;
    GameUI& ui_;

    bool processPlayerAction(PlayerAction action, Enemy& enemy, std::string& message);
    bool processEnemyTurn(Enemy& enemy, std::string& message);
};

#endif
