#ifndef GAME_H
#define GAME_H

#include "combat/CombatSystem.h"
#include "extensions/EnemyManager.h"
#include "extensions/LuaEngine.h"
#include "game/Player.h"
#include "ui/GameUI.h"

class Game {
public:
    Game();
    bool run();

private:
    Player player_;
    LuaEngine lua_;
    EnemyManager enemyManager_;
    GameUI ui_;
    CombatSystem combat_;

    bool initialize();
};

#endif
