#!/bin/sh
set -e

echo "Compiling for Linux..."

cp -u ../tools/merger/out/full/sfw.h sfw.h
cp -u ../tools/merger/out/full/sfw.cpp sfw.cpp
cp -u ../tools/merger/out/full/sfw_3rd.m sfw_3rd.m

mkdir -p build

ccache g++ -Wall -g -c sfw.cpp -o ./build/sfw.o
ccache g++ -Wall -g -c ./scene/scenes/main_menu_scene.cpp -o ./build/main_menu_scene.o
ccache g++ -Wall -g -c ./scene/scenes/game_scene.cpp -o ./build/game_scene.o
ccache g++ -Wall -g -c ./scene/scenes/pause_menu_scene.cpp -o ./build/pause_menu_scene.o
ccache g++ -Wall -g -c ./scene/scenes/game_over_scene.cpp -o ./build/game_over_scene.o
ccache g++ -Wall -g -c ./mapgen/map_generator.cpp -o ./build/map_generator.o
ccache g++ -Wall -g -c ./roomgen/room_generator.cpp -o ./build/room_generator.o
ccache g++ -Wall -g -c ./roomgen/room_renderer.cpp -o ./build/room_renderer.o
ccache g++ -Wall -g -c ./entity/entity.cpp -o ./build/entity.o
ccache g++ -Wall -g -c ./entity/entityconfig.cpp -o ./build/entity_config.o
ccache g++ -Wall -g -c ./entity/animconfig.cpp -o ./build/anim_config.o
ccache g++ -Wall -g -c ./entity/player/player.cpp -o ./build/player.o
ccache g++ -Wall -g -c ./entity/enemy/enemy.cpp -o ./build/enemy.o
ccache g++ -Wall -g -c main.cpp -o ./build/main.o

ccache g++ -Wall -static-libgcc -static-libstdc++ -g \
    ./build/sfw.o \
    ./build/main_menu_scene.o \
    ./build/game_scene.o \
    ./build/pause_menu_scene.o \
    ./build/game_over_scene.o \
    ./build/map_generator.o \
    ./build/room_generator.o \
    ./build/room_renderer.o \
    ./build/entity.o \
    ./build/entity_config.o \
    ./build/anim_config.o \
    ./build/player.o \
    ./build/enemy.o \
    ./build/main.o \
    -lX11 -o game