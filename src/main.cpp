#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include "game.hpp"
#include "GameRenderer.hpp"
#include "UIManager.hpp"
#include<SFML/System.hpp>

using namespace sf ;

int main() {
    RenderWindow window(sf::VideoMode(1080, 720), "Tower Defense");
    window.setFramerateLimit(60);

    Music backgroundMusic;
    if (!backgroundMusic.openFromFile("assets/music.ogg")) {
        return EXIT_FAILURE;
    }
    backgroundMusic.setLoop(true);
    backgroundMusic.setVolume(50);
    backgroundMusic.play();

    Map gameMap("assets/map.txt");
    Game game(gameMap);
    GameRenderer renderer(window, game);
    UIManager ui(window, game);

    Clock clock;
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();

        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();
            ui.handleEvent(event);
        }

        game.update(deltaTime);

        window.clear();
        renderer.render();
        ui.render();
        window.display();

        if (game.getState() == GameState::GAME_OVER || game.getState() == GameState::VICTORY) {
            backgroundMusic.stop();
           sleep(seconds(3));
            window.close();
        }
    }

    return 0;
}
