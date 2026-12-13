//
// Created by Bendi on 12/4/2026.
//

#include "room_generator.h"

RoomLayout RoomGenerator::generate(unsigned int world_seed, Coords coords, const Room &room_data) {
    RoomLayout layout{};

    const unsigned int room_seed = Random::generateRoomSeed(world_seed, coords);
    Random rng(room_seed);

    constexpr int MID_X = ROOM_WIDTH / 2;  // 8 (0..16 közepe)
    constexpr int MID_Y = ROOM_HEIGHT / 2; // 4 (0..8 közepe)

	// 1. Padló generálása minden mezőre
    for (int y = 0; y < ROOM_HEIGHT; ++y) {
        for (int x = 0; x < ROOM_WIDTH; ++x) {
            Tile &tile = layout.tiles[y][x];
            tile.object = TILE_NONE;
            tile.rotation = ROT_0;

            // Súlyozott véletlen padló: többnyire sima kő, ritkábban repedés/láva
            unsigned int roll = rng.range(0, 99);
        	if (x == 0 || y == 0 || x == ROOM_WIDTH - 1 || y == ROOM_HEIGHT - 1) {
        		tile.floor = FLOOR_0;
        	}else if (roll < 70) {
                tile.floor = FLOOR_0;
            } else if (roll < 85) {
                tile.floor = FLOOR_1;
            } else if (roll < 95) {
                tile.floor = FLOOR_2;
            } else {
                tile.floor = FLOOR_3;
            }


        }
    }

    // 2. Sarkok elhelyezése (a tilesetben a WALL_CORNER bal felső sarok)
    layout.tiles[0][0].object = WALL_CORNER;
    layout.tiles[0][0].rotation = ROT_0;

    layout.tiles[0][ROOM_WIDTH - 1].object = WALL_CORNER;
    layout.tiles[0][ROOM_WIDTH - 1].rotation = ROT_90;

    layout.tiles[ROOM_HEIGHT - 1][ROOM_WIDTH - 1].object = WALL_CORNER;
    layout.tiles[ROOM_HEIGHT - 1][ROOM_WIDTH - 1].rotation = ROT_180;

    layout.tiles[ROOM_HEIGHT - 1][0].object = WALL_CORNER;
    layout.tiles[ROOM_HEIGHT - 1][0].rotation = ROT_270;

    // 3. Felső és alsó falak (a tilesetben a WALL_SIDE és DOOR felső falhoz igazodik)
    for (int x = 1; x < ROOM_WIDTH - 1; ++x) {
        // Felső fal (y = 0)
        if (x == MID_X && room_data.hasDoor(UP)) {
            layout.tiles[0][x].object = DOOR;
            layout.tiles[0][x].rotation = ROT_0;
        } else {
            layout.tiles[0][x].object = WALL_SIDE;
            layout.tiles[0][x].rotation = ROT_0;
        }

        // Alsó fal (y = ROOM_HEIGHT - 1)
        if (x == MID_X && room_data.hasDoor(DOWN)) {
            layout.tiles[ROOM_HEIGHT - 1][x].object = DOOR;
            layout.tiles[ROOM_HEIGHT - 1][x].rotation = ROT_180;
        } else {
            layout.tiles[ROOM_HEIGHT - 1][x].object = WALL_SIDE;
            layout.tiles[ROOM_HEIGHT - 1][x].rotation = ROT_180;
        }
    }

    // 4. Bal és jobb oldali falak
    for (int y = 1; y < ROOM_HEIGHT - 1; ++y) {
        // Bal fal (x = 0)
        if (y == MID_Y && room_data.hasDoor(LEFT)) {
            layout.tiles[y][0].object = DOOR;
            layout.tiles[y][0].rotation = ROT_270;
        } else {
            layout.tiles[y][0].object = WALL_SIDE;
            layout.tiles[y][0].rotation = ROT_270;
        }

        // Jobb fal (x = ROOM_WIDTH - 1)
        if (y == MID_Y && room_data.hasDoor(RIGHT)) {
            layout.tiles[y][ROOM_WIDTH - 1].object = DOOR;
            layout.tiles[y][ROOM_WIDTH - 1].rotation = ROT_90;
        } else {
            layout.tiles[y][ROOM_WIDTH - 1].object = WALL_SIDE;
            layout.tiles[y][ROOM_WIDTH - 1].rotation = ROT_90;
        }
    }

    // 5. Belső akadályok generálása
    // A kezdőszobában (0,0) nem rakunk akadályt, hogy tiszta legyen az indulás
    if (coords.x == 0 && coords.y == 0) {
        return layout;
    }

    for (int y = 1; y < ROOM_HEIGHT - 1; ++y) {
        for (int x = 1; x < ROOM_WIDTH - 1; ++x) {
            if (isDoorwayBuffer(x, y, room_data) || layout.tiles[y][x].floor == FLOOR_3) {
                continue;
            }

            // ~12% eséllyel kerül akadály egy belső mezőre
            if (rng.chance(12)) {
                layout.tiles[y][x].object = rng.chance(50) ? OBSTACLE_0 : OBSTACLE_1;
                layout.tiles[y][x].rotation = ROT_0;
            }
        }
    }

    return layout;
}

bool RoomGenerator::isDoorwayBuffer(int x, int y, const Room &room_data) noexcept {
    constexpr int MID_X = ROOM_WIDTH / 2;
    constexpr int MID_Y = ROOM_HEIGHT / 2;

    // Ajtók előtti 2x3-as zóna szabadon hagyása, hogy ne szoruljon be a játékos
    if (room_data.hasDoor(UP) && y <= 2 && (x >= MID_X - 1 && x <= MID_X + 1)) {
        return true;
    }
    if (room_data.hasDoor(DOWN) && y >= ROOM_HEIGHT - 3 && (x >= MID_X - 1 && x <= MID_X + 1)) {
        return true;
    }
    if (room_data.hasDoor(LEFT) && x <= 2 && (y >= MID_Y - 1 && y <= MID_Y + 1)) {
        return true;
    }
    if (room_data.hasDoor(RIGHT) && x >= ROOM_WIDTH - 3 && (y >= MID_Y - 1 && y <= MID_Y + 1)) {
        return true;
    }

    return false;
}