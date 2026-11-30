#include "combat/CombatSystem.h"

#include <algorithm>

CombatSystem::CombatSystem(
    Player& player,
    LuaEngine& lua,
    EnemyManager& enemies,
    GameUI& ui
)
    : player_(player),
      lua_(lua),
      enemies_(enemies),
      ui_(ui) {
}

bool CombatSystem::processPlayerAction(
    PlayerAction action,
    Enemy& enemy,
    std::string& message
) {
    switch (action) {
        case PlayerAction::Attack: {
            const int damage = player_.attack();
            enemy.takeDamage(damage);
            message = "Вы нанесли " + std::to_string(damage) + " урона.";

            if (!enemy.isAlive()) {
                message += " " + enemy.getName() + " повержен!";
            }
            return true;
        }
        case PlayerAction::Potion:
            if (player_.usePotion()) {
                message = "Вы восстановили 35 HP.";
                return true;
            }
            message = "Зелье недоступно: нет зелий или здоровье полное.";
            return false;
        case PlayerAction::Status:
            message = "Ваше здоровье: " + std::to_string(player_.getHealth()) +
                      "/" + std::to_string(player_.getMaxHealth()) +
                      ". Зелий: " + std::to_string(player_.getPotions()) + ".";
            return false;
        case PlayerAction::Quit:
            message = "Вы покинули сражение.";
            return false;
    }

    return false;
}

bool CombatSystem::processEnemyTurn(Enemy& enemy, std::string& message) {
    if (!enemies_.reloadBehavior(enemy)) {
        message = "Ошибка расширения " + enemy.getName() +
                  ". Противник пропускает ход.";
        return false;
    }

    int damage = 0;
    if (!lua_.callEnemyAttack(enemy.getId(), player_.getHealth(), damage)) {
        message = "Не удалось выполнить атаку " + enemy.getName() +
                  ". Противник пропускает ход.";
        return false;
    }

    damage = std::max(0, damage);
    player_.takeDamage(damage);
    message = enemy.getName() + " нанёс " + std::to_string(damage) + " урона.";

    if (!player_.isAlive()) {
        message += " Вы погибли.";
    }

    return true;
}

bool CombatSystem::fight(Enemy& enemy) {
    std::string message = "Встречен противник: " + enemy.getName() + "!";

    while (player_.isAlive() && enemy.isAlive() && ui_.isOpen()) {
        ui_.showBattle(player_, enemy, message);
        const PlayerAction action = ui_.waitForAction();

        if (action == PlayerAction::Quit) {
            return false;
        }

        const bool consumedTurn = processPlayerAction(action, enemy, message);
        if (!consumedTurn || !enemy.isAlive()) {
            continue;
        }

        processEnemyTurn(enemy, message);
    }

    return player_.isAlive() && ui_.isOpen();
}
