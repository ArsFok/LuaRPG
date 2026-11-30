#include "game/Game.h"

#include <iostream>

Game::Game()
    : player_("Герой"),
      lua_(),
      enemyManager_(lua_),
      ui_(),
      combat_(player_, lua_, enemyManager_, ui_) {
}

bool Game::initialize() {
    if (!lua_.isInitialized()) {
        std::cerr << "Не удалось инициализировать Lua.\n";
        return false;
    }

    if (!ui_.initialize()) {
        return false;
    }

    if (!enemyManager_.loadEnemies()) {
        std::cerr << "Не удалось загрузить ни одного противника.\n";
        return false;
    }

    return true;
}

bool Game::run() {
    if (!initialize()) {
        return false;
    }

    bool allEnemiesDefeated = true;
    bool playerExited = false;
    std::string lastEnemyId;

    for (Enemy& enemy : enemyManager_.getEnemies()) {
        if (!player_.isAlive() || !ui_.isOpen()) {
            allEnemiesDefeated = false;
            break;
        }

        lastEnemyId = enemy.getId();

        if (!combat_.fight(enemy)) {
            allEnemiesDefeated = false;
            playerExited = player_.isAlive();
            break;
        }
    }

    if (ui_.isOpen()) {
        if (!player_.isAlive()) {
            EndScreenType type = EndScreenType::DefeatForest;

            if (lastEnemyId == "skeleton") {
                type = EndScreenType::DefeatRuins;
            } else if (lastEnemyId == "dragon") {
                type = EndScreenType::DefeatVolcano;
            }

            ui_.showEndScreen("Поражение",
                              "Герой пал в бою. Попробуйте снова!",
                              type);
        } else if (allEnemiesDefeated) {
            ui_.showEndScreen("Победа!",
                              "Вы победили всех противников. Отличная работа!",
                              EndScreenType::Victory);
        } else if (playerExited) {
            ui_.showEndScreen("Выход из игры",
                              "Сражение было прервано.",
                              EndScreenType::Exit);
        }
        ui_.waitForClose();
    }

    return true;
}
