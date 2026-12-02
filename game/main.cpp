#include "SFML/Graphics/Color.hpp"
#include "SFML/System/Vector2.hpp"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <array>
#include <fstream>
#include <nlohmann/json.hpp>
#include <print>
#include <string>
#include <string_view>
#include <vector>

const std::string_view g_menuTexturePath{"assets/ui/main-menu.png"};
const std::string_view g_pauseTexturePath{"assets/ui/pause-menu.png"};
const std::string_view g_settingsTexturePath{"assets/ui/settings-menu.png"};
const std::string_view g_roomTexturePath{"assets/ui/rooms/room-normal.png"};
const std::string_view g_openRightDoorTexturePath{
    "assets/ui/doors/door-normal-right-open.png"};
const std::string_view g_playerTexturePath{"assets/ui/sprites/player.png"};
const std::string_view g_tearTexturePath{"assets/ui/sprites/tear.png"};
const std::string_view g_backgroundTexturePath("assets/ui/menu-background.png");
const std::string_view g_flyTexturePath("assets/ui/sprites/enemy-1-fly.png");
const std::string_view g_gameOverTexturePath{"assets/ui/game-over.png"};
const std::string_view g_closedRightDoorTexturePath(
    "assets/ui/doors/door-normal-right-closed.png");
const std::string_view
    g_openLeftDoorTexturePath("assets/ui/doors/door-normal-left-open.png");
const std::string_view
    g_closedLeftDoorTexturePath("assets/ui/doors/door-normal-left-closed.png");
const std::string_view g_bossRoomTexturePath("assets/ui/rooms/room-boss.png");
const std::string_view
    g_openBossDoorTexturePath("assets/ui/doors/door-boss-top-open.png");
const std::string_view
    g_closedBossDoorTexturePath("assets/ui/doors/door-boss-top-closed.png");
const std::string_view g_bossTexturePath("assets/ui/sprites/boss.png");
const std::string_view g_victoryTexturePath{"assets/ui/victory.png"};
const std::string_view g_bossTearTexturePath{
    "assets/ui/sprites/enemy-boss-tear.png"};
const std::string_view g_enemy2TexturePath{"assets/ui/sprites/enemy-2.png"};
const std::string_view g_slimeTexturePath{"assets/ui/sprites/enemy-3.png"};

const std::string_view g_settingsFontPath{"assets/ui/LilitaOne-Regular.ttf"};
struct Shot {
    sf::CircleShape shape{};
    sf::Vector2f direction{};
    float distanceTraveled{};
};

struct Enemy {
    sf::RectangleShape shape{};
    float hp{5.f};
};

struct RoomTemplate {
    std::string type{};
    std::array<std::string, 7> grid{};
};

enum class Screen { MainMenu, Playing, Pause, Settings, GameOver, Victory };

void wallCycle(auto& activeWalls, auto& playerBounds, auto& previousPosition,
               auto& player) {
    for (const auto& wall : activeWalls) {
        if (playerBounds.findIntersection(wall.getGlobalBounds())) {
            player.setPosition(previousPosition);
            break;
        }
    }
}

bool path(auto& texture, const auto texturePath) {
    if (!(texture.loadFromFile(texturePath))) {
        std::println("unable to open {}", texturePath);
        return false;
    }
    return true;
}

int main() {
    Screen screen{Screen::MainMenu};
    Screen settingsReturnScreen{};

    bool pendingFullscreen{false};
    bool appliedFullscreen{false};

    // создание объектов сцены
    sf::VideoMode windowedMode({1600, 900});
    sf::VideoMode fullscreenMode({1920, 1080});
    sf::RenderWindow window(windowedMode, "tiny-crypt");
    sf::View gameView{};
    gameView.setCenter({400, 300});
    gameView.setSize({1066.67, 600});
    window.setView(gameView);
    window.setKeyRepeatEnabled(false);

    // создание и проверка загрузки ассетов, комнат, дверей
    sf::Texture menuTexture{};
    if (!(path(menuTexture, g_menuTexturePath)))
        return 1;
    sf::Texture pauseTexture{};
    if (!(path(pauseTexture, g_pauseTexturePath)))
        return 1;
    sf::Texture settingsTexture{};
    if (!(path(settingsTexture, g_settingsTexturePath)))
        return 1;
    sf::Texture roomTexture{};
    if (!(path(roomTexture, g_roomTexturePath)))
        return 1;
    sf::Texture openRightDoorTexture{};
    if (!(path(openRightDoorTexture, g_openRightDoorTexturePath)))
        return 1;
    sf::Texture playerTexture{};
    if (!(path(playerTexture, g_playerTexturePath)))
        return 1;
    sf::Texture tearTexture{};
    if (!(path(tearTexture, g_tearTexturePath)))
        return 1;
    sf::Texture backgroundTexture{};
    if (!(path(backgroundTexture, g_backgroundTexturePath)))
        return 1;
    sf::Texture flyTexture{};
    if (!(path(flyTexture, g_flyTexturePath)))
        return 1;
    sf::Texture gameOverTexture{};
    if (!(path(gameOverTexture, g_gameOverTexturePath)))
        return 1;
    sf::Texture closedRightDoorTexture{};
    if (!(path(closedRightDoorTexture, g_closedRightDoorTexturePath)))
        return 1;
    sf::Texture openLeftDoorTexture{};
    if (!(path(openLeftDoorTexture, g_openLeftDoorTexturePath)))
        return 1;
    sf::Texture closedLeftDoorTexture{};
    if (!(path(closedLeftDoorTexture, g_closedLeftDoorTexturePath)))
        return 1;
    sf::Texture bossRoomTexture{};
    if (!(path(bossRoomTexture, g_bossRoomTexturePath)))
        return 1;
    sf::Texture openBossDoorTexture{};
    if (!(path(openBossDoorTexture, g_openBossDoorTexturePath)))
        return 1;
    sf::Texture closedBossDoorTexture{};
    if (!(path(closedBossDoorTexture, g_closedBossDoorTexturePath)))
        return 1;
    sf::Texture bossTexture{};
    if (!(path(bossTexture, g_bossTexturePath)))
        return 1;
    sf::Texture victoryTexture{};
    if (!(path(victoryTexture, g_victoryTexturePath)))
        return 1;
    sf::Texture bossTearTexture{};
    if (!(path(bossTearTexture, g_bossTearTexturePath)))
        return 1;
    sf::Texture enemy2Texture{};
    if (!(path(enemy2Texture, g_enemy2TexturePath)))
        return 1;
    sf::Texture slimeTexture{};
    if (!(path(slimeTexture, g_slimeTexturePath)))
        return 1;

    // проверка и подгрузка шрифта
    sf::Font settingsFont{};
    if (!(settingsFont.openFromFile(g_settingsFontPath))) {
        std::println("unable to open {}", g_settingsFontPath);
        return 1;
    }

    std::array<std::string, 3> roomPaths{
        "rooms/start.json",
        "rooms/combat.json",
        "rooms/boss.json",
    };
    std::array<RoomTemplate, 3> rooms{};
    for (std::size_t i{0}; i < rooms.size(); ++i) {
        auto& roomPath = roomPaths[i];
        auto& room = rooms[i];
        std::ifstream roomFile{roomPath};
        if (!(roomFile.is_open())) {
            std::println("unable to open {}", roomPath);
            return 1;
        }
        try {
            auto roomJson = nlohmann::json::parse(roomFile);
            auto typeValue = roomJson.at("type");
            room.type = typeValue.get<std::string>();
            if (room.type != "normal" && room.type != "boss") {
                std::println("unknown room type");
                return 1;
            }
            auto gridValue = roomJson.at("grid");
            if (!(gridValue.is_array()) ||
                gridValue.size() != room.grid.size()) {
                std::println("an array of 7 was expected");
                return 1;
            }
            room.grid = gridValue.get<std::array<std::string, 7>>();
            for (auto& row : room.grid) {
                if (row.size() != 14) {
                    std::println("{}", row.size());
                    return 1;
                }
                auto invalidColumn = row.find_first_not_of('.');
                if (invalidColumn != std::string::npos) {
                    std::println("dots only in the room grid");
                    return 1;
                }
            }
        } catch (const nlohmann::json::exception& error) {
            std::println("{}, {}", roomPath, error.what());
            return 1;
        }
    }
    // шрифт
    sf::Text displayModeText({settingsFont});
    displayModeText.setCharacterSize(24);
    displayModeText.setFillColor(sf::Color::Black);

    // худ
    sf::Text healthText({settingsFont});
    healthText.setCharacterSize(24);
    healthText.setPosition({-110, 22});

    // спрайты для меню
    sf::Sprite menuSprite{menuTexture};
    menuSprite.setPosition({70, 39});
    menuSprite.setScale({0.468f, 0.468f});
    sf::Sprite pauseSprite{pauseTexture};
    pauseSprite.setPosition({146, 94});
    pauseSprite.setScale({0.365f, 0.365f});
    sf::Sprite settingsSprite(settingsTexture);
    settingsSprite.setPosition({72, 63.5});
    settingsSprite.setScale({0.444f, 0.444f});
    sf::Sprite backgroundSprite(backgroundTexture);
    backgroundSprite.setPosition(gameView.getCenter() -
                                 gameView.getSize() / 2.f);
    backgroundSprite.setScale({0.69445f, 0.69445f});
    sf::Sprite gameOverSprite(gameOverTexture);
    gameOverSprite.setScale({0.365f, 0.365f});
    gameOverSprite.setPosition({144, 95});
    sf::Sprite victorySprite(victoryTexture);
    victorySprite.setScale({0.365f, 0.365f});
    victorySprite.setPosition({144.f, 95.f});
    sf::RectangleShape victoryExitButton({385.f, 60.f});
    victoryExitButton.setPosition({220.f, 284.f});

    // спрайты для игры
    sf::Sprite roomSprite(roomTexture);
    roomSprite.setPosition({-44.44f, 50.f});
    roomSprite.setScale({0.463f, 0.463f});
    sf::Sprite rightDoorSprite(openRightDoorTexture);
    rightDoorSprite.setPosition({718.58f, 248.16f});
    rightDoorSprite.setScale({0.463f, 0.463f});
    sf::Sprite leftDoorSprite(openLeftDoorTexture);
    leftDoorSprite.setPosition({11.f, 248.16f});
    leftDoorSprite.setScale({0.463f, 0.463f});
    sf::Sprite rightBossDoorSprite(openBossDoorTexture);
    rightBossDoorSprite.setPosition({754.f, 300.f});
    rightBossDoorSprite.setRotation(sf::degrees(90.f));
    rightBossDoorSprite.setScale({0.463f, 0.463f});
    rightBossDoorSprite.setOrigin(sf::Vector2f{openBossDoorTexture.getSize()} /
                                  2.f);
    sf::Sprite leftBossDoorSprite(openBossDoorTexture);
    leftBossDoorSprite.setPosition({46.f, 300.f});
    leftBossDoorSprite.setRotation(sf::degrees(-90.f));
    leftBossDoorSprite.setScale({0.463f, 0.463f});
    leftBossDoorSprite.setOrigin(sf::Vector2f{openBossDoorTexture.getSize()} /
                                 2.f);
    sf::Sprite playerSprite(playerTexture);
    playerSprite.setScale({0.125f, 0.125f});
    sf::Sprite tearSprite(tearTexture);
    tearSprite.setScale({0.0375f, 0.0375f});
    sf::Sprite flySprite(flyTexture);
    flySprite.setScale({0.2143f, 0.2143f});
    sf::Sprite enemy2Sprite(enemy2Texture);
    enemy2Sprite.setScale({0.15f, 0.15f});
    sf::Sprite slimeSprite(slimeTexture);
    slimeSprite.setScale({0.18f, 0.18f});
    std::array<sf::Sprite*, 3> enemySprites{
        &flySprite,
        &enemy2Sprite,
        &slimeSprite,
    };
    for (auto* sprite : enemySprites) {
        sprite->setOrigin(sprite->getLocalBounds().size / 2.f);
    }
    sf::Sprite bossTearSprite(bossTearTexture);
    bossTearSprite.setOrigin({160.f, 160.f});
    bossTearSprite.setScale({0.05, 0.05f});
    sf::Sprite bossSprite(bossTexture);
    bossSprite.setOrigin({210.f, 220.f});
    bossSprite.setPosition({400.f, 300.f});
    bossSprite.setScale({0.2045f, 0.2045f});

    // персонаж и слезы
    sf::RectangleShape player({40.f, 40.f});
    player.setPosition({380, 280});
    sf::CircleShape shot(6.f);
    std::vector<Shot> shots{};
    std::vector<Shot> bossShots{};
    float playerHp{3.f};
    float damageCooldown{0.f};

    std::array<Enemy, 3> enemies{};
    std::array<sf::Vector2f, 3> enemySpawns{{
        {500.f, 280.f},
        {440.f, 190.f},
        {525.f, 365.f},
    }};

    auto resetEnemies = [&enemies, &enemySpawns]() {
        for (std::size_t i{0}; i < enemies.size(); ++i) {
            enemies[i].shape.setSize({30.f, 30.f});
            enemies[i].shape.setPosition(enemySpawns[i]);
            enemies[i].hp = 5.f;
        }
    };
    resetEnemies();

    auto enemiesAlive = [&enemies]() {
        return std::ranges::any_of(
            enemies, [](const Enemy& enemy) { return enemy.hp > 0.f; });
    };

    // босс
    Enemy boss{};
    boss.shape.setSize({90.f, 90.f});
    boss.shape.setPosition({355.f, 255.f});
    boss.hp = 20.f;

    // коллизия стен и дверей
    sf::RectangleShape leftWall({65, 320});
    leftWall.setPosition({11, 141});
    sf::RectangleShape rightWall({65, 320});
    rightWall.setPosition({724, 141});

    sf::RectangleShape topWall({778, 69});
    topWall.setPosition({11, 72});
    sf::RectangleShape bottomWall({778, 69});
    bottomWall.setPosition({11, 461});

    sf::RectangleShape rightDoor({24, 80});
    rightDoor.setPosition({700, 260});
    sf::RectangleShape leftDoor({24, 80});
    leftDoor.setPosition({76, 260});

    // кнопки в главном меню, меню паузы, настройках и на экране смерти
    sf::RectangleShape newButton({240, 64});
    newButton.setPosition({280, 282});
    sf::RectangleShape mainSettingsButton({216, 44});
    mainSettingsButton.setPosition({288, 400});
    sf::RectangleShape settingsBackButton({110, 50});
    settingsBackButton.setPosition({185, 450});
    sf::RectangleShape settingsApplyButton({120, 50});
    settingsApplyButton.setPosition({535, 450});
    sf::RectangleShape displayModeLeftButton({40, 40});
    displayModeLeftButton.setPosition({387, 260});
    sf::RectangleShape displayModeRightButton({40, 40});
    displayModeRightButton.setPosition({657, 260});
    sf::RectangleShape exitButton({240, 52});
    exitButton.setPosition({280, 445});
    sf::RectangleShape resumeButton({340, 52});
    resumeButton.setPosition({255, 230});
    sf::RectangleShape pauseExitButton({284, 52});
    pauseExitButton.setPosition({270, 398});
    sf::RectangleShape returnButton({290, 48});
    returnButton.setPosition({270, 345});
    sf::RectangleShape settingsButton({200, 46});
    settingsButton.setPosition({315, 290});
    sf::RectangleShape tryAgainButton({345, 65});
    tryAgainButton.setPosition({255, 285});
    sf::RectangleShape gameOverExitButton({185, 75});
    gameOverExitButton.setPosition({310, 370});

    // стены комнаты для отрисовки и проверки столкновений
    std::array walls{rightWall, leftWall, topWall, bottomWall};

    // покраска второй комнаты в циановый
    auto secondRoomWalls = walls;

    int currentRoom{0};

    // переключаем комнату только в момент входа в дверь
    bool wasOnDoor{false};

    float shotInterval{1.f / 2.73f};
    float shotCooldown{0.f};
    float bossShotCooldown{0.f};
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

    // лямбда для того что бы при новой игре всё реально начиналось сначала
    auto startNewGame = [&player, &screen, &currentRoom, &shots, &shotCooldown,
                         &lastAttackKey, &wasOnDoor, &resetEnemies, &playerHp,
                         &damageCooldown, &bossShots, &boss,
                         &bossShotCooldown]() {
        player.setPosition({380, 280});
        currentRoom = 0;
        wasOnDoor = false;
        shots.clear();
        resetEnemies();
        playerHp = 3.f;
        damageCooldown = 0.f;
        shotCooldown = 0;
        bossShots.clear();
        boss.hp = 20.f;
        bossShotCooldown = 0.f;
        lastAttackKey = sf::Keyboard::Key::Unknown;
        screen = Screen::Playing;
    };

    sf::RectangleShape pauseOverlay({gameView.getSize()});
    pauseOverlay.setPosition(gameView.getCenter() - gameView.getSize() / 2.f);
    pauseOverlay.setFillColor(sf::Color(0, 0, 0, 153));

    // сам цикл игры
    while (window.isOpen()) {
        auto elapsed{frameClock.restart()};
        float deltaSeconds{elapsed.asSeconds()};
        if (shotCooldown > 0 && screen == Screen::Playing) {
            shotCooldown -= deltaSeconds;
        }

        bool applyDisplayModeRequested{false};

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
                auto resumeBounds = resumeButton.getGlobalBounds();
                auto pauseExitBounds = pauseExitButton.getGlobalBounds();
                auto returnBounds = returnButton.getGlobalBounds();
                auto settingssBounds = settingsButton.getGlobalBounds();
                auto mainSettingsBounds = mainSettingsButton.getGlobalBounds();
                auto settingsBackBounds = settingsBackButton.getGlobalBounds();
                auto displayModeLeftBounds =
                    displayModeLeftButton.getGlobalBounds();
                auto displayModeRightBounds =
                    displayModeRightButton.getGlobalBounds();
                auto settingsApplyBounds =
                    settingsApplyButton.getGlobalBounds();
                auto tryAgainBounds = tryAgainButton.getGlobalBounds();
                auto gameOverExitBounds = gameOverExitButton.getGlobalBounds();
                bool clickedNew = newBounds.contains(clickPosition);
                bool clickedExit = exitBounds.contains(clickPosition);
                bool clickedResume = resumeBounds.contains(clickPosition);
                bool clickedExitButton =
                    pauseExitBounds.contains(clickPosition);
                bool clickedReturn = returnBounds.contains(clickPosition);
                bool clickedSettings = settingssBounds.contains(clickPosition);
                bool clickedMainSettings =
                    mainSettingsBounds.contains(clickPosition);
                bool clickedSettingsBack =
                    settingsBackBounds.contains(clickPosition);
                bool clickedDisplayModeLeft =
                    displayModeLeftBounds.contains(clickPosition);
                bool clickedDisplayModeRight =
                    displayModeRightBounds.contains(clickPosition);
                bool clickedApply = settingsApplyBounds.contains(clickPosition);
                bool clickedTryAgain = tryAgainBounds.contains(clickPosition);
                bool clickedExitGameOver =
                    gameOverExitBounds.contains(clickPosition);
                if (clickedApply && screen == Screen::Settings &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left) {
                    applyDisplayModeRequested = true;
                }
                if ((clickedDisplayModeLeft || clickedDisplayModeRight) &&
                    screen == Screen::Settings &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left) {
                    pendingFullscreen = !pendingFullscreen;
                }
                if (clickedNew && screen == Screen::MainMenu &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left) {
                    startNewGame();
                }
                if ((clickedExit && screen == Screen::MainMenu &&
                     mouseButtonPressed->button == sf::Mouse::Button::Left) ||
                    (clickedExitButton && screen == Screen::Pause &&
                     mouseButtonPressed->button == sf::Mouse::Button::Left)) {
                    window.close();
                }
                if (clickedResume && screen == Screen::Pause &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left) {
                    screen = Screen::Playing;
                }
                if (clickedReturn && screen == Screen::Pause &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left) {
                    screen = Screen::MainMenu;
                }
                if (clickedSettings && screen == Screen::Pause) {
                    if (mouseButtonPressed->button == sf::Mouse::Button::Left) {
                        settingsReturnScreen = screen;
                        screen = Screen::Settings;
                    }
                    continue;
                }
                if (clickedMainSettings && screen == Screen::MainMenu) {
                    if (mouseButtonPressed->button == sf::Mouse::Button::Left) {
                        settingsReturnScreen = screen;
                        screen = Screen::Settings;
                    }
                }
                if (clickedSettingsBack && screen == Screen::Settings &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left) {
                    screen = settingsReturnScreen;
                    continue;
                }
                if (clickedTryAgain && screen == Screen::GameOver &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left) {
                    startNewGame();
                    continue;
                }
                if (clickedExitGameOver && screen == Screen::GameOver &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left) {
                    screen = Screen::MainMenu;
                    continue;
                }
                if (screen == Screen::Victory &&
                    mouseButtonPressed->button == sf::Mouse::Button::Left &&
                    victoryExitButton.getGlobalBounds().contains(
                        clickPosition)) {
                    screen = Screen::MainMenu;
                    continue;
                }
            }

            // выстрелы слез в определенном направлении
            if (auto keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (screen == Screen::MainMenu) {
                    if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        startNewGame();
                    }
                    continue;
                }
                if (screen == Screen::Victory) {
                    continue;
                }
                if (screen == Screen::Settings) {
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        screen = settingsReturnScreen;
                    }
                    continue;
                }
                if (screen == Screen::GameOver) {
                    if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        startNewGame();
                    }
                    continue;
                }
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    if (screen == Screen::Pause) {
                        screen = Screen::Playing;
                    } else {
                        screen = Screen::Pause;
                    }
                }
                if (screen == Screen::Pause) {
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

            // смена режима окна в настройках
            if (applyDisplayModeRequested &&
                pendingFullscreen != appliedFullscreen) {
                window.create(pendingFullscreen ? fullscreenMode : windowedMode,
                              "tiny-crypt",
                              pendingFullscreen ? sf::State::Fullscreen
                                                : sf::State::Windowed);
                window.setView(gameView);
                window.setKeyRepeatEnabled(false);
                appliedFullscreen = pendingFullscreen;
            }

            // главное меню
            if (screen == Screen::MainMenu) {
                window.clear();
                window.draw(backgroundSprite);
                window.draw(menuSprite);
                window.display();
                continue;
            }

            // меню настроек
            if (screen == Screen::Settings) {
                window.clear();
                window.draw(backgroundSprite);
                window.draw(settingsSprite);
                auto displayModeLabel =
                    pendingFullscreen ? "FULLSCREEN" : "WINDOWED";
                displayModeText.setString(displayModeLabel);
                displayModeText.setPosition({470, 261});
                window.draw(displayModeText);
                window.display();
                continue;
            }

            const auto& activeWalls =
                currentRoom == 1 ? secondRoomWalls : walls;
            if (screen == Screen::Playing) {
                sf::Vector2f direction({0.f, 0.f});
                if (damageCooldown > 0) {
                    damageCooldown -= deltaSeconds;
                }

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
                for (const auto& wall : activeWalls) {
                    if (playerBounds.findIntersection(wall.getGlobalBounds())) {
                        player.setPosition(previousPosition);
                        break;
                    }
                }
                previousPosition = player.getPosition();
                player.move({0.f, stepY});
                playerBounds = player.getGlobalBounds();
                for (const auto& wall : activeWalls) {
                    if (playerBounds.findIntersection(wall.getGlobalBounds())) {
                        player.setPosition(previousPosition);
                        break;
                    }
                }

                // переход из разных комнат при заходе в дверь
                playerBounds = player.getGlobalBounds();

                bool onLeftDoor =
                    playerBounds.findIntersection(leftDoor.getGlobalBounds())
                        .has_value();
                bool onRightDoor =
                    playerBounds.findIntersection(rightDoor.getGlobalBounds())
                        .has_value();
                bool doorsUnlocked = currentRoom != 1 || !enemiesAlive();
                if ((!wasOnDoor && doorsUnlocked) &&
                    (currentRoom != 2 || boss.hp <= 0.f)) {
                    int previousRoom = currentRoom;
                    if (onRightDoor && currentRoom < 2) {
                        ++currentRoom;
                        player.setPosition({104.f, 280.f});
                    } else if (onLeftDoor && currentRoom > 0) {
                        --currentRoom;
                        player.setPosition({640.f, 280.f});
                    }
                    if (currentRoom != previousRoom) {
                        bossShots.clear();
                        shots.clear();
                        playerBounds = player.getGlobalBounds();
                    }
                }
                wasOnDoor = onLeftDoor || onRightDoor;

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

                // рисуем босса и его тычки
                if (currentRoom == 2 && boss.hp > 0.f) {
                    bossShotCooldown -= deltaSeconds;
                    if (bossShotCooldown <= 0.f) {
                        auto toPlayer =
                            player.getPosition() - sf::Vector2f{400.f, 300.f};
                        if (toPlayer != sf::Vector2f{}) {
                            Shot bossShot;
                            bossShot.shape.setRadius(8.f);
                            bossShot.shape.setPosition({400.f, 300.f});
                            bossShot.shape.setOrigin({8.f, 8.f});
                            bossShot.direction = toPlayer.normalized();
                            bossShots.push_back(bossShot);
                            bossShotCooldown = 1.f;
                        }
                    }
                }

                for (auto& shots : bossShots) {
                    shots.shape.move(shots.direction * (180.f * deltaSeconds));
                }
                auto shouldRemoveBossShot =
                    [&activeWalls, &playerBounds, &playerHp,
                     &damageCooldown](const auto& bossShot) {
                        for (const auto& wall : activeWalls) {
                            if ((bossShot.shape.getGlobalBounds())
                                    .findIntersection(wall.getGlobalBounds())) {
                                return true;
                            }
                        }
                        if (bossShot.shape.getGlobalBounds().findIntersection(
                                playerBounds)) {
                            if (damageCooldown <= 0.f) {
                                playerHp -= 0.5f;
                                damageCooldown = 1.f;
                            }
                            return true;
                        }
                        return false;
                    };
                std::erase_if(bossShots, shouldRemoveBossShot);

                // проверка отвечающая true для одной слезы
                // та ещё дичь
                auto shouldRemoveShot = [&activeWalls, &enemies, &currentRoom,
                                         &boss](const auto& shot) {
                    if (shot.distanceTraveled >= 80) {
                        return true;
                    }
                    for (const auto& wall : activeWalls) {
                        if ((shot.shape.getGlobalBounds())
                                .findIntersection(wall.getGlobalBounds())) {
                            return true;
                        }
                    }
                    if (currentRoom == 1) {
                        for (auto& enemy : enemies) {
                            if (enemy.hp > 0.f &&
                                shot.shape.getGlobalBounds().findIntersection(
                                    enemy.shape.getGlobalBounds())) {
                                enemy.hp -= 3.5f;
                                return true;
                            }
                        }
                    }

                    // ахахаха условие
                    if (currentRoom == 2 && boss.hp > 0.1f &&
                        shot.shape.getGlobalBounds().findIntersection(
                            boss.shape.getGlobalBounds())) {
                        boss.hp -= 3.5f;
                        return true;
                    }
                    return false;
                };
                std::erase_if(shots, shouldRemoveShot);

                if (currentRoom == 1) {
                    for (auto& enemy : enemies) {
                        if (enemy.hp <= 0.1f) {
                            continue;
                        }
                        auto toPlayer =
                            player.getPosition() - enemy.shape.getPosition();
                        if (toPlayer != sf::Vector2f{}) {
                            auto step = std::min(60.f * deltaSeconds,
                                                 toPlayer.length());
                            enemy.shape.move(toPlayer.normalized() * step);
                        }
                        if (damageCooldown <= 0.f &&
                            playerBounds.findIntersection(
                                enemy.shape.getGlobalBounds())) {
                            playerHp -= 0.5f;
                            damageCooldown = 1.f;
                        }
                    }
                }
                if (playerHp <= 0.f) {
                    playerHp = 0.f;
                    screen = Screen::GameOver;
                } else if (currentRoom == 2 && boss.hp <= 0.f) {
                    screen = Screen::Victory;
                }
            }

            // отрисовка всего по порядку
            window.clear();
            roomSprite.setTexture(rooms[currentRoom].type == "boss"
                                      ? bossRoomTexture
                                      : roomTexture,
                                  true);
            window.draw(roomSprite);

            bool doorsLocked = currentRoom == 1 && enemiesAlive();
            if (currentRoom < 2) {
                if (currentRoom == 1) {
                    rightBossDoorSprite.setTexture(doorsLocked
                                                       ? closedBossDoorTexture
                                                       : openBossDoorTexture,
                                                   true);
                    window.draw(rightBossDoorSprite);
                } else {
                    window.draw(rightDoorSprite);
                }
            }
            if (currentRoom > 0) {
                if (currentRoom == 2) {
                    leftBossDoorSprite.setTexture(boss.hp > 0.1f
                                                      ? closedBossDoorTexture
                                                      : openBossDoorTexture,
                                                  true);
                    window.draw(leftBossDoorSprite);
                } else {
                    leftDoorSprite.setTexture(doorsLocked
                                                  ? closedLeftDoorTexture
                                                  : openLeftDoorTexture,
                                              true);
                    window.draw(leftDoorSprite);
                }
            }

            if (currentRoom == 1) {
                for (std::size_t i{0}; i < enemies.size(); ++i) {
                    if (enemies[i].hp > 0.f) {
                        auto& sprite = *enemySprites[i];
                        sprite.setPosition(enemies[i].shape.getPosition() +
                                           sf::Vector2f{15.f, 15.f});
                        window.draw(sprite);
                    }
                }
            }
            if (currentRoom == 2 && boss.hp > 0.f) {
                window.draw(bossSprite);
            }
            if (currentRoom == 2) {
                for (auto& shots : bossShots) {
                    bossTearSprite.setPosition(shots.shape.getPosition());
                    window.draw(bossTearSprite);
                }
            }
            auto spritePosition = player.getPosition();
            spritePosition.y -= 8.f;
            playerSprite.setPosition(spritePosition);
            window.draw(playerSprite);
            for (const auto& shoot : shots) {
                tearSprite.setPosition(shoot.shape.getPosition());
                window.draw(tearSprite);
            }
            const auto healthLabel = std::format("HP: {} / 3", playerHp);
            healthText.setString(healthLabel);
            window.draw(healthText);
            if (screen == Screen::Pause) {
                window.draw(pauseOverlay);
                window.draw(pauseSprite);
            }
            if (screen == Screen::GameOver) {
                window.draw(pauseOverlay);
                window.draw(gameOverSprite);
            }
            if (screen == Screen::Victory) {
                window.draw(pauseOverlay);
                window.draw(victorySprite);
            }
            window.display();
        }
    }
    return 0;
}
