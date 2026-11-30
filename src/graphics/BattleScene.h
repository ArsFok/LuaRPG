#ifndef BATTLE_SCENE_H
#define BATTLE_SCENE_H

#include "game/Enemy.h"

#include <SFML/Graphics.hpp>
#include <string>

class BattleScene {
public:
    BattleScene();

    bool load();
    void draw(sf::RenderTarget& target, const Enemy& enemy);

private:
    sf::Texture forestTexture_;
    sf::Texture ruinsTexture_;
    sf::Texture volcanoTexture_;
    sf::Texture heroTexture_;
    sf::Texture goblinTexture_;
    sf::Texture skeletonTexture_;
    sf::Texture dragonTexture_;

    sf::Sprite background_;
    sf::Sprite hero_;
    sf::Sprite enemy_;

    bool loaded_;

    const sf::Texture* textureForEnemy(const std::string& id) const;
    const sf::Texture* backgroundForEnemy(const std::string& id) const;
    void drawGroundShadow(sf::RenderTarget& target, float x, float y,
                          float width, float height) const;
};

#endif
