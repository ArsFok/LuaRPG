#include "graphics/BattleScene.h"

#include <algorithm>
#include <iostream>

#ifndef LUA_RPG_RESOURCES_DIR
#define LUA_RPG_RESOURCES_DIR "resources"
#endif

namespace {
std::string resourcePath(const std::string& file) {
    return std::string(LUA_RPG_RESOURCES_DIR) + "/" + file;
}

void fitBackground(sf::Sprite& sprite, const sf::Texture& texture) {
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
}

void fitCharacter(
    sf::Sprite& sprite,
    const sf::Texture& texture,
    float centerX,
    float groundY,
    float maxWidth,
    float maxHeight
) {
    sprite.setTexture(texture, true);

    const sf::Vector2u size = texture.getSize();
    if (size.x == 0 || size.y == 0) {
        return;
    }

    const float scaleX = maxWidth / static_cast<float>(size.x);
    const float scaleY = maxHeight / static_cast<float>(size.y);
    const float scale = std::min(scaleX, scaleY);

    sprite.setScale(scale, scale);
    sprite.setOrigin(
        static_cast<float>(size.x) / 2.f,
        static_cast<float>(size.y)
    );
    sprite.setPosition(centerX, groundY);
}
}

BattleScene::BattleScene()
    : loaded_(false) {
}

bool BattleScene::load() {
    const bool forestOk = forestTexture_.loadFromFile(
        resourcePath("battle_forest.png"));
    const bool ruinsOk = ruinsTexture_.loadFromFile(
        resourcePath("battle_ruins.png"));
    const bool volcanoOk = volcanoTexture_.loadFromFile(
        resourcePath("battle_volcano.png"));
    const bool heroOk = heroTexture_.loadFromFile(resourcePath("hero.png"));
    const bool goblinOk = goblinTexture_.loadFromFile(resourcePath("goblin.png"));
    const bool skeletonOk = skeletonTexture_.loadFromFile(resourcePath("skeleton.png"));
    const bool dragonOk = dragonTexture_.loadFromFile(resourcePath("dragon.png"));

    if (!forestOk || !ruinsOk || !volcanoOk || !heroOk ||
        !goblinOk || !skeletonOk || !dragonOk) {
        std::cerr << "[SCENE] Не удалось загрузить один или несколько ресурсов.\n";
        return false;
    }

    loaded_ = true;
    return true;
}

const sf::Texture* BattleScene::textureForEnemy(const std::string& id) const {
    if (id == "goblin") {
        return &goblinTexture_;
    }
    if (id == "skeleton") {
        return &skeletonTexture_;
    }
    if (id == "dragon") {
        return &dragonTexture_;
    }
    std::cerr << "[SCENE] Неизвестный ID противника: " << id
              << ". Используется спрайт гоблина.\n";
    return &goblinTexture_;
}

const sf::Texture* BattleScene::backgroundForEnemy(const std::string& id) const {
    if (id == "skeleton") {
        return &ruinsTexture_;
    }
    if (id == "dragon") {
        return &volcanoTexture_;
    }
    return &forestTexture_;
}

void BattleScene::drawGroundShadow(
    sf::RenderTarget& target,
    float x,
    float y,
    float width,
    float height
) const {
    sf::CircleShape shadow(width / 2.f);
    shadow.setScale(1.f, height / width);
    shadow.setPosition(x, y);
    shadow.setFillColor(sf::Color(12, 17, 15, 125));
    target.draw(shadow);
}

void BattleScene::draw(sf::RenderTarget& target, const Enemy& enemy) {
    if (!loaded_) {
        return;
    }

    fitBackground(background_, *backgroundForEnemy(enemy.getId()));
    target.draw(background_);

    // Ground shadows are centered under the characters.
    drawGroundShadow(target, 165.f, 407.f, 160.f, 28.f);
    drawGroundShadow(target, 585.f, 407.f, 160.f, 28.f);

    // All character PNGs use a 1254x1254 canvas. Fit them to the
    // available battle area instead of applying an arbitrary large scale.
    fitCharacter(hero_, heroTexture_, 245.f, 430.f, 270.f, 285.f);
    target.draw(hero_);

    const sf::Texture* enemyTexture = textureForEnemy(enemy.getId());
    float enemyMaxWidth = 250.f;
    float enemyMaxHeight = 270.f;

    if (enemy.getId() == "dragon") {
        enemyMaxWidth = 330.f;
        enemyMaxHeight = 285.f;
    }

    fitCharacter(enemy_, *enemyTexture, 665.f, 430.f,
                 enemyMaxWidth, enemyMaxHeight);
    target.draw(enemy_);
}
