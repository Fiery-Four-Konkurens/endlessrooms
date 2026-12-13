//
// Created by Bendi on 12/4/2026.
//

#ifndef FIERY_FOUR_ROOM_LAYOUT_H
#define FIERY_FOUR_ROOM_LAYOUT_H

constexpr int ROOM_WIDTH = 17;
constexpr int ROOM_HEIGHT = 9;

constexpr int TILE_SIZE = 32;
constexpr float TILE_SCALE = 3; // Pixeltriplázás, hogy nagyobb legyen a kép: Nearest neighbour
//TODO ablakméretre igazítani a scale-t

constexpr int ROOM_PIXEL_WIDTH = ROOM_WIDTH * TILE_SIZE * TILE_SCALE;
constexpr int ROOM_PIXEL_HEIGHT = ROOM_HEIGHT * TILE_SIZE * TILE_SCALE;

enum TileID : unsigned char
{
    FLOOR_0 = 0,
    FLOOR_1 = 1,
    FLOOR_2 = 2,
    FLOOR_3 = 3,

    WALL_CORNER = 4,
    WALL_SIDE = 5,

    OBSTACLE_0 = 6,
    OBSTACLE_1 = 7,

    DOOR = 8,

    TILE_NONE = 255
};

enum TileRotation : unsigned char
{
    ROT_0 = 0,
    ROT_90 = 1,
    ROT_180 = 2,
    ROT_270 = 3
};

struct Tile
{
    TileID floor; //Padló réteg
    TileID object; //Objektum réteg
    TileRotation rotation; //Objektum rotáció

    bool isSolid() const noexcept
    {
        return object == WALL_CORNER
            || object == WALL_SIDE
            || object == OBSTACLE_0
            || object == OBSTACLE_1;
    }
};

struct RoomLayout
{
    Tile tiles[ROOM_HEIGHT][ROOM_WIDTH];

    bool isSolid(int x, int y) const noexcept
    {
        if (x < 0 || x >= ROOM_WIDTH ||
            y < 0 || y >= ROOM_HEIGHT)
            return true;

        return tiles[y][x].isSolid();
    }
};


#endif //FIERY_FOUR_ROOM_LAYOUT_H
