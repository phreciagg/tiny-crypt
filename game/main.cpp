#include "SFML/Graphics/Color.hpp"
#include "SFML/System/Vector2.hpp"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <array>
#include <vector>

struct Shot {
    sf::CircleShape shape{};
    sf::Vector2f direction{};
    float distanceTraveled{};
};

enum class Screen { MainMenu, Playing };

void wallCycle(auto& activeWalls, auto& playerBounds, auto& previousPosition,
               auto& player) {
    for (const auto& wall : activeWalls) {
        if (playerBounds.findIntersection(wall.getGlobalBounds())) {
            player.setPosition(previousPosition);
            break;
        }
    }
}

bool rockCheck(auto& inSecondRoom, const auto& rock, const auto& playerBounds) {
    if (!inSecondRoom) {
        if (playerBounds.findIntersection(rock.getGlobalBounds())) {
            return true;
        }
    }
    return false;
}

int main() {
    Screen screen{Screen::MainMenu};
    // создание объектов сцены
    sf::VideoMode mode({800, 600});
    sf::RenderWindow window(mode, "tiny-crypt");
    window.setKeyRepeatEnabled(false);
    sf::Texture menuTexture{};
    if (!(menuTexture.loadFromFile("assets/ui/main-menu.png"))) {
        return 1;
    }
    sf::Sprite menuSprite{menuTexture};
    menuSprite.setPosition({70, 39});
    sf::RectangleShape player({40.f, 40.f});
    player.setPosition({380, 280});
    sf::CircleShape shot(6.f);
    std::vector<Shot> shots{};
    sf::RectangleShape rightWall({24, 320});
    rightWall.setPosition({560, 140});
    sf::RectangleShape leftWall({24, 320});
    leftWall.setPosition({240, 140});
    sf::RectangleShape topWall({344, 24});
    topWall.setPosition({240, 140});
    sf::RectangleShape bottomWall({344, 24});
    bottomWall.setPosition({240, 436});
    sf::RectangleShape door({24, 80});
    door.setPosition({536, 260});
    door.setFillColor(sf::Color::Green);
    sf::RectangleShape rock({40, 40});
    rock.setPosition({450, 280});
    sf::RectangleShape newButton({240, 64});
    newButton.setPosition({280, 282});
    sf::RectangleShape exitButton({240, 52});
    exitButton.setPosition({280, 445});

    // стены комнаты для отрисовки и проверки столкновений
    std::array walls{rightWall, leftWall, topWall, bottomWall};

    // покраска второй комнаты в циановый
    auto secondRoomWalls = walls;
    for (auto& wall : secondRoomWalls) {
        wall.setFillColor(sf::Color::Cyan);
    }

    bool inSecondRoom{false};

    // переключаем комнату только в момент входа в дверь
    bool wasOnDoor{false};

    float shotInterval{1.f / 2.73f};
    float shotCooldown{0.f};
    sf::Clock frameClock({});

    sf::Keyboard::Key lastAttackKey{sf::Keyboard::Key::Unknown};
    sf::Vector2f lastAttackDirection(0, 0);

    auto spawnShot = [&player, &shot, &shots](sf::Vector2f shotDirection) {
        auto playerPosition = player.getPosition();
        auto spawnOffset = shotDirection * 26.f;
        shot.setPosition({playerPosition.x + spawnOffset.x + 14,
                          playerPosition.y + spawnOffset.y + 14});
        shots.push_back(Shot{shot, shotDirection});
    };

    // сам цикл игры
    while (window.isOpen()) {
        auto elapsed{frameClock.restart()};
        float deltaSeconds{elapsed.asSeconds()};
        if (shotCooldown > 0) {
            shotCooldown -= deltaSeconds;
        }

        // ивент для распознования действий игрока
        while (auto event = window.pollEvent()) {

            // ловим событие крестика
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // ловим событие нажатия мыши в меню
            if (auto mouseButtonPressed =
                    event->getIf<sf::Event::MouseButtonPressed>()) {
                auto clickPosition =
                    window.mapPixelToCoords(mouseButtonPressed->position);
                auto newBounds = newButton.getGlobalBounds();
                auto exitBounds = exitButton.getGlobalBounds();
                bool clickedNew = newBounds.contains(clickPosition);
                bool clickedExit = exitBounds.contains(clickPosition);
                if (clickedNew && screen == Screen::MainMenu &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left) {
                    screen = Screen::Playing;
                }
                if (clickedExit && screen == Screen::MainMenu &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left) {
                    window.close();
                }
            }

            // выстрелы слез в определенном направлении
            if (auto keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (screen == Screen::MainMenu) {
                    if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        screen = Screen::Playing;
                    }
                    continue;
                }
                sf::Vector2f shotDirection({0, 0});
                if (keyPressed->code == sf::Keyboard::Key::D) {
                    shotDirection = {1, 0};
                }
                if (keyPressed->code == sf::Keyboard::Key::A) {
                    shotDirection = {-1, 0};
                }
                if (keyPressed->code == sf::Keyboard::Key::W) {
                    shotDirection = {0, -1};
                }
                if (keyPressed->code == sf::Keyboard::Key::S) {
                    shotDirection = {0, 1};
                }
                if (shotDirection.x != 0 || shotDirection.y != 0) {
                    lastAttackKey = keyPressed->code;
                    lastAttackDirection = shotDirection;
                    spawnShot(shotDirection);
                    shotCooldown = shotInterval;
                }
            }
        }

        if (window.isOpen()) {
            // главное меню
            if (screen == Screen::MainMenu) {
                window.clear(sf::Color::Black);
                window.draw(menuSprite);
                window.display();
                continue;
            }

            const auto& activeWalls = inSecondRoom ? secondRoomWalls : walls;
            sf::Vector2f direction({0.f, 0.f});

            // движение игрока
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
                direction.x += 1.f;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
                direction.x -= 1.f;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
                direction.y += 1.f;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
                direction.y -= 1.f;
            }
            if (direction.x != 0 || direction.y != 0) {
                direction = direction.normalized();
            }

            // проверяем столкновение отдельно по каждой оси
            // чтобы игрок мог скользить вдоль стены
            auto previousPosition{player.getPosition()};
            auto stepX{direction.x * (200.f * deltaSeconds)};
            auto stepY{direction.y * (200.f * deltaSeconds)};
            player.move({stepX, 0.f});
            auto playerBounds{player.getGlobalBounds()};
            if (rockCheck(inSecondRoom, rock, playerBounds)) {
                player.setPosition(previousPosition);
            }
            // первый цикл по стенам по x
            wallCycle(activeWalls, playerBounds, previousPosition, player);
            previousPosition = player.getPosition();
            player.move({0.f, stepY});
            playerBounds = player.getGlobalBounds();
            if (rockCheck(inSecondRoom, rock, playerBounds)) {
                player.setPosition(previousPosition);
            }
            // второй цикл по стенам по y
            wallCycle(activeWalls, playerBounds, previousPosition, player);

            // переход из разных комнат при заходе в дверь
            playerBounds = player.getGlobalBounds();
            auto doorIntersection =
                playerBounds.findIntersection(door.getGlobalBounds());
            bool onDoor = doorIntersection.has_value();
            if (onDoor && !wasOnDoor) {
                inSecondRoom = !inSecondRoom;
            }
            wasOnDoor = onDoor;

            // тоже дичь полнейшая клянусь
            if (window.hasFocus() && shotCooldown <= 0 &&
                lastAttackKey != sf::Keyboard::Key::Unknown &&
                sf::Keyboard::isKeyPressed(lastAttackKey)) {
                spawnShot(lastAttackDirection);
                shotCooldown = shotInterval;
            }

            // реализация самих выстрелов
            auto frameDistance = 350.f * deltaSeconds;
            for (auto& shoot : shots) {
                shoot.shape.move(shoot.direction * frameDistance);
                shoot.distanceTraveled += frameDistance;
            }

            // проверка отвечающая true для одной слезы
            // та ещё дичь
            auto shouldRemoveShot = [&activeWalls, &inSecondRoom,
                                     &rock](const auto& shot) {
                if (shot.distanceTraveled >= 80) {
                    return true;
                }
                if (rockCheck(inSecondRoom, rock,
                              shot.shape.getGlobalBounds())) {
                    return true;
                }
                for (const auto& wall : activeWalls) {
                    if ((shot.shape.getGlobalBounds())
                            .findIntersection(wall.getGlobalBounds())) {
                        return true;
                    }
                }
                return false;
            };
            std::erase_if(shots, shouldRemoveShot);

            window.clear();
            for (const auto& wall : activeWalls) {
                window.draw(wall);
            }
            if (!inSecondRoom) {
                window.draw(rock);
            }
            // отрисовка всего по порядку
            window.draw(door);
            window.draw(player);
            for (const auto& shoot : shots) {
                window.draw(shoot.shape);
            }
            window.display();
        }
    }
    return 0;
}
