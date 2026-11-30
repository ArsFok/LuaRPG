#include "ui/GameUI.h"

#include <algorithm>
#include <iostream>

#ifndef LUA_RPG_FONT_PATH
#define LUA_RPG_FONT_PATH "resources/DejaVuSans.ttf"
#endif

#ifndef LUA_RPG_RESOURCES_DIR
#define LUA_RPG_RESOURCES_DIR "resources"
#endif

namespace {
std::string resourcePath(const std::string& file) {
    return std::string(LUA_RPG_RESOURCES_DIR) + "/" + file;
}
}

GameUI::GameUI()
    : window_(),
      initialized_(false) {
}

bool GameUI::initialize() {
    if (!font_.loadFromFile(LUA_RPG_FONT_PATH)) {
        std::cerr << "[UI] Не удалось загрузить шрифт: "
                  << LUA_RPG_FONT_PATH << '\n';
        return false;
    }

    if (!battleScene_.load()) {
        return false;
    }

    const bool endScreensLoaded =
        victoryTexture_.loadFromFile(resourcePath("end_victory.png")) &&
        defeatForestTexture_.loadFromFile(resourcePath("end_defeat_forest.png")) &&
        defeatRuinsTexture_.loadFromFile(resourcePath("end_defeat_ruins.png")) &&
        defeatVolcanoTexture_.loadFromFile(resourcePath("end_defeat_volcano.png"));

    if (!endScreensLoaded) {
        std::cerr << "[UI] Не удалось загрузить фоны финальных экранов.\n";
        return false;
    }

    window_.create(sf::VideoMode(900, 620), "LuaRPG  SFML Edition");
    window_.setFramerateLimit(60);
    initialized_ = true;
    return true;
}

void GameUI::drawText(
    const std::string& value,
    float x,
    float y,
    unsigned size,
    const sf::Color& color
) {
    sf::Text text;
    text.setFont(font_);
    text.setString(sf::String::fromUtf8(value.begin(), value.end()));
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setPosition(x, y);
    window_.draw(text);
}

void GameUI::drawHealthBar(float x, float y, float width, int health, int maxHealth) {
    sf::RectangleShape background(sf::Vector2f(width, 14.f));
    background.setPosition(x, y);
    background.setFillColor(sf::Color(65, 65, 75));
    window_.draw(background);

    const float ratio = maxHealth > 0
        ? static_cast<float>(std::max(0, health)) / static_cast<float>(maxHealth)
        : 0.f;

    sf::RectangleShape fill(sf::Vector2f(width * ratio, 14.f));
    fill.setPosition(x, y);
    fill.setFillColor(sf::Color(70, 190, 105));
    window_.draw(fill);
}

void GameUI::showBattle(
    const Player& player,
    const Enemy& enemy,
    const std::string& message
) {
    if (!initialized_ || !window_.isOpen()) {
        return;
    }

    window_.clear(sf::Color(24, 27, 38));
    battleScene_.draw(window_, enemy);

    sf::RectangleShape playerPanel(sf::Vector2f(365.f, 122.f));
    playerPanel.setPosition(20.f, 18.f);
    playerPanel.setFillColor(sf::Color(18, 22, 34, 235));
    playerPanel.setOutlineThickness(3.f);
    playerPanel.setOutlineColor(sf::Color(190, 137, 65));
    window_.draw(playerPanel);

    sf::RectangleShape enemyPanel(sf::Vector2f(365.f, 122.f));
    enemyPanel.setPosition(515.f, 18.f);
    enemyPanel.setFillColor(sf::Color(18, 22, 34, 235));
    enemyPanel.setOutlineThickness(3.f);
    enemyPanel.setOutlineColor(sf::Color(165, 83, 73));
    window_.draw(enemyPanel);

    drawText(player.getName(), 42.f, 27.f, 22, sf::Color(245, 220, 166));
    drawText("HP: " + std::to_string(player.getHealth()) + " / " +
             std::to_string(player.getMaxHealth()), 42.f, 57.f, 16);
    drawHealthBar(42.f, 82.f, 320.f, player.getHealth(), player.getMaxHealth());
    drawText("Атака: " + std::to_string(player.getAttackPower()),
             42.f, 101.f, 13, sf::Color(220, 210, 190));
    drawText("Зелья: " + std::to_string(player.getPotions()),
             190.f, 101.f, 13, sf::Color(220, 210, 190));

    drawText(enemy.getName(), 538.f, 27.f, 22, sf::Color(245, 205, 176));
    drawText("HP: " + std::to_string(enemy.getHealth()) + " / " +
             std::to_string(enemy.getMaxHealth()), 538.f, 57.f, 16);
    drawHealthBar(538.f, 82.f, 320.f, enemy.getHealth(), enemy.getMaxHealth());

    sf::RectangleShape controlsPanel(sf::Vector2f(285.f, 150.f));
    controlsPanel.setPosition(20.f, 450.f);
    controlsPanel.setFillColor(sf::Color(18, 22, 34, 242));
    controlsPanel.setOutlineThickness(3.f);
    controlsPanel.setOutlineColor(sf::Color(190, 137, 65));
    window_.draw(controlsPanel);

    sf::RectangleShape messagePanel(sf::Vector2f(555.f, 150.f));
    messagePanel.setPosition(325.f, 450.f);
    messagePanel.setFillColor(sf::Color(18, 22, 34, 242));
    messagePanel.setOutlineThickness(3.f);
    messagePanel.setOutlineColor(sf::Color(190, 137, 65));
    window_.draw(messagePanel);

    drawText("1 / A  Атаковать", 42.f, 468.f, 17, sf::Color(255, 215, 125));
    drawText("2 / H  Зелье", 42.f, 500.f, 17, sf::Color(155, 225, 170));
    drawText("3 / S  Статус", 42.f, 532.f, 17);
    drawText("Esc     Выход", 42.f, 564.f, 17, sf::Color(240, 145, 145));

    drawText("ЖУРНАЛ БОЯ", 348.f, 466.f, 14, sf::Color(255, 215, 125));
    drawText(message, 348.f, 495.f, 17, sf::Color(240, 238, 226));

    window_.display();
}

PlayerAction GameUI::waitForAction() {
    while (window_.isOpen()) {
        sf::Event event{};
        while (window_.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window_.close();
                return PlayerAction::Quit;
            }

            if (event.type == sf::Event::KeyPressed) {
                switch (event.key.code) {
                    case sf::Keyboard::Num1:
                    case sf::Keyboard::Numpad1:
                    case sf::Keyboard::A:
                        return PlayerAction::Attack;
                    case sf::Keyboard::Num2:
                    case sf::Keyboard::Numpad2:
                    case sf::Keyboard::H:
                        return PlayerAction::Potion;
                    case sf::Keyboard::Num3:
                    case sf::Keyboard::Numpad3:
                    case sf::Keyboard::S:
                        return PlayerAction::Status;
                    case sf::Keyboard::Escape:
                    case sf::Keyboard::Num0:
                    case sf::Keyboard::Numpad0:
                        return PlayerAction::Quit;
                    default:
                        break;
                }
            }
        }
    }

    return PlayerAction::Quit;
}

const sf::Texture& GameUI::textureForEndScreen(EndScreenType type) const {
    switch (type) {
        case EndScreenType::Victory:
            return victoryTexture_;
        case EndScreenType::DefeatForest:
            return defeatForestTexture_;
        case EndScreenType::DefeatRuins:
            return defeatRuinsTexture_;
        case EndScreenType::DefeatVolcano:
            return defeatVolcanoTexture_;
        case EndScreenType::Exit:
            return victoryTexture_;
    }
    return victoryTexture_;
}

void GameUI::drawFittedBackground(const sf::Texture& texture) {
    sf::Sprite sprite;
    sprite.setTexture(texture, true);

    const sf::Vector2u size = texture.getSize();
    if (size.x == 0 || size.y == 0) {
        return;
    }

    const float scaleX = 900.f / static_cast<float>(size.x);
    const float scaleY = 620.f / static_cast<float>(size.y);
    const float scale = std::max(scaleX, scaleY);
    sprite.setScale(scale, scale);

    const float renderedWidth = static_cast<float>(size.x) * scale;
    const float renderedHeight = static_cast<float>(size.y) * scale;
    sprite.setPosition((900.f - renderedWidth) / 2.f,
                       (620.f - renderedHeight) / 2.f);

    window_.draw(sprite);
}

void GameUI::showEndScreen(
    const std::string& title,
    const std::string& message,
    EndScreenType type
) {
    if (!initialized_ || !window_.isOpen()) {
        return;
    }

    window_.clear(sf::Color(24, 27, 38));
    drawFittedBackground(textureForEndScreen(type));

    sf::RectangleShape veil(sf::Vector2f(900.f, 620.f));
    if (type == EndScreenType::Victory) {
        veil.setFillColor(sf::Color(12, 18, 26, 120));
    } else if (type == EndScreenType::Exit) {
        veil.setFillColor(sf::Color(12, 18, 26, 145));
    } else {
        veil.setFillColor(sf::Color(18, 8, 12, 165));
    }
    window_.draw(veil);

    sf::RectangleShape panel(sf::Vector2f(700.f, 250.f));
    panel.setPosition(100.f, 185.f);
    panel.setFillColor(sf::Color(15, 18, 28, 215));
    panel.setOutlineThickness(3.f);
    panel.setOutlineColor(
        type == EndScreenType::Victory
            ? sf::Color(220, 185, 92)
            : (type == EndScreenType::Exit
                   ? sf::Color(145, 165, 205)
                   : sf::Color(180, 80, 80))
    );
    window_.draw(panel);

    drawText("LuaRPG", 120.f, 205.f, 26, sf::Color(255, 216, 120));
    drawText(title, 120.f, 255.f, 34,
             type == EndScreenType::Victory
                 ? sf::Color(255, 228, 170)
                 : (type == EndScreenType::Exit
                        ? sf::Color(220, 230, 250)
                        : sf::Color(255, 188, 188)));
    drawText(message, 120.f, 320.f, 20, sf::Color(240, 238, 226));
    drawText("Нажмите Enter или Esc, чтобы закрыть окно.",
             120.f, 395.f, 18, sf::Color(200, 205, 218));

    window_.display();
}

void GameUI::waitForClose() {
    while (window_.isOpen()) {
        sf::Event event{};
        while (window_.waitEvent(event)) {
            if (event.type == sf::Event::Closed ||
                (event.type == sf::Event::KeyPressed &&
                 (event.key.code == sf::Keyboard::Escape ||
                  event.key.code == sf::Keyboard::Enter))) {
                window_.close();
                return;
            }
        }
    }
}

bool GameUI::isOpen() const {
    return window_.isOpen();
}
