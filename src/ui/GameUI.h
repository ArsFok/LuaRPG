#ifndef GAME_UI_H
#define GAME_UI_H

#include "game/Enemy.h"
#include "game/Player.h"
#include "graphics/BattleScene.h"

#include <SFML/Graphics.hpp>
#include <string>

enum class PlayerAction {
    Attack,
    Potion,
    Status,
    Quit
};

enum class EndScreenType {
    Victory,
    DefeatForest,
    DefeatRuins,
    DefeatVolcano,
    Exit
};

class GameUI {
public:
    GameUI();

    bool initialize();
    void showBattle(const Player& player, const Enemy& enemy, const std::string& message);
    PlayerAction waitForAction();
    void showEndScreen(const std::string& title,
                       const std::string& message,
                       EndScreenType type);
    void waitForClose();
    bool isOpen() const;

private:
    sf::RenderWindow window_;
    sf::Font font_;
    BattleScene battleScene_;
    sf::Texture victoryTexture_;
    sf::Texture defeatForestTexture_;
    sf::Texture defeatRuinsTexture_;
    sf::Texture defeatVolcanoTexture_;
    bool initialized_;

    void drawText(const std::string& value, float x, float y, unsigned size,
                  const sf::Color& color = sf::Color::White);
    void drawHealthBar(float x, float y, float width, int health, int maxHealth);
    const sf::Texture& textureForEndScreen(EndScreenType type) const;
    void drawFittedBackground(const sf::Texture& texture);
};

#endif
