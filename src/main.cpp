#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include "game.hpp"
#include "GameRenderer.hpp"
#include "UIManager.hpp"
#include<SFML/System.hpp>
#include <algorithm>
#include <iostream>
#include <exception>

using namespace sf ;

int main() try {
    RenderWindow window(sf::VideoMode(1080, 720), "Tower Defense Prototype", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    // Legacy audio is not played; use only audio you own or have permission to distribute.

    Map gameMap("assets/map.txt");
    Game game(gameMap);
    GameRenderer renderer(window, game);
    UIManager ui(window, game);

    Clock clock;
    while (window.isOpen()) {
        float deltaTime = std::min(clock.restart().asSeconds(), 0.1f);

        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed ||
                (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape))
                window.close();
            ui.handleEvent(event);
        }

        if (!window.isOpen()) break;
        game.update(deltaTime);

        window.clear();
        renderer.render();
        ui.render();
        window.display();


    }

    return 0;
} catch (const std::exception& error) {
    std::cerr << "Startup failed: " << error.what() << '\n';
    return 1;
}
