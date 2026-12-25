//
// Created by Bendi on 12/4/2026.
//

#ifndef FIERY_FOUR_ROOM_LAYOUT_H
#define FIERY_FOUR_ROOM_LAYOUT_H

constexpr int ROOM_WIDTH = 17;
constexpr int ROOM_HEIGHT = 9;

constexpr int TILE_SIZE = 32;

constexpr int ROOM_PIXEL_WIDTH = ROOM_WIDTH * TILE_SIZE;
constexpr int ROOM_PIXEL_HEIGHT = ROOM_HEIGHT * TILE_SIZE;

inline float calculate_room_scale(int window_width, int window_height) noexcept
{
    const float width_scale = static_cast<float>(window_width) / ROOM_PIXEL_WIDTH;
    const float height_scale = static_cast<float>(window_height) / ROOM_PIXEL_HEIGHT;
    const float fit_scale = width_scale < height_scale ? width_scale : height_scale;
    return fit_scale < 1.0f ? 1.0f : static_cast<float>(static_cast<int>(fit_scale));
}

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

	bool isWall() const noexcept {
    	return object == WALL_CORNER
			|| object == WALL_SIDE;
    }

	float getObstacleRadius() const noexcept {
    	switch (object) {
    		case OBSTACLE_0:
    		case OBSTACLE_1:
    			return 6.5f;
    		default:
    			return 0.0f;
    	}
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

	bool isWall(int x, int y) const noexcept {
    	if (x < 0 || x >= ROOM_WIDTH ||
			y < 0 || y >= ROOM_HEIGHT)
    		return true;

    	return tiles[y][x].isWall();
    }
};


#endif //FIERY_FOUR_ROOM_LAYOUT_H
