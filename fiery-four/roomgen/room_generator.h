//
// Created by Bendi on 12/4/2026.
//

#ifndef FIERY_FOUR_ROOM_GENERATOR_H
#define FIERY_FOUR_ROOM_GENERATOR_H

#include "room_layout.h"
#include "../common/Coords.h"
#include "../common/Room.h"
#include "../common/Random.h"

class RoomGenerator {
public:
	static RoomLayout generate(unsigned int world_seed, Coords coords, const Room &room_data);

private:
	static bool isDoorwayBuffer(int x, int y, const Room &room_data) noexcept;
};

#endif //FIERY_FOUR_ROOM_GENERATOR_H
