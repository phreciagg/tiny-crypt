# --- MAIN --- #

cmake_minimum_required(VERSION 3.25)

project(tiny-crypt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(tiny-crypt main.cpp)

include(FetchContent)

target_link_libraries(
    tiny-crypt 
    PRIVATE SFML::Graphics nlohmann_json::nlohmann_json
)

# --- SFML --- #

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
)

FetchContent_MakeAvailable(SFML)

# --- json reader ---

FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)

FetchContent_MakeAvailable(json)

# --- main game ---

configure_file(
    "../assets/ui/main-menu.png"
    "assets/ui/main-menu.png"
    COPYONLY
)

configure_file(
    "../assets/ui/pause-menu.png"
    "assets/ui/pause-menu.png"
    COPYONLY
)

configure_file(
    "../assets/ui/settings-menu.png"
    "assets/ui/settings-menu.png"
    COPYONLY
)

configure_file(
    "../assets/ui/LilitaOne-Regular.ttf"
    "assets/ui/LilitaOne-Regular.ttf"
    COPYONLY
)

configure_file(
    "../rooms/normal-01.json"
    "rooms/normal-01.json"
    COPYONLY
)

configure_file(
    "../assets/ui/rooms/room-normal.png"
    "assets/ui/rooms/room-normal.png"
    COPYONLY
)

configure_file(
    "../assets/ui/doors/door-normal-right-open.png"
    "assets/ui/doors/door-normal-right-open.png"
    COPYONLY
)

configure_file(
    "../assets/ui/sprites/player.png"
    "assets/ui/sprites/player.png"
    COPYONLY
)

configure_file(
    "../assets/ui/sprites/tear.png"
    "assets/ui/sprites/tear.png"
    COPYONLY
)

configure_file(
    "../assets/ui/menu-background.png"
    "assets/ui/menu-background.png"
    COPYONLY
)

configure_file(
    "../assets/ui/sprites/enemy-1-fly.png"
    "assets/ui/sprites/enemy-1-fly.png"
    COPYONLY
)

configure_file(
    "../assets/ui/game-over.png"
    "assets/ui/game-over.png"
    COPYONLY
)
