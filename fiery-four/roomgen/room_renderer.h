//
// Created by Bendi on 12/4/2026.
//

#ifndef KONKURENS_GAME_ROOM_RENDERER_H
#define KONKURENS_GAME_ROOM_RENDERER_H

#include "../sfw.h"
#include "room_layout.h"

class RoomRenderer {
public:
	RoomRenderer();
	~RoomRenderer() = default;

	bool load_tileset(const String &path);
	void render(Renderer *renderer, const RoomLayout &layout, Vector2 offset, float tile_scale) const;

private:
	Ref<Texture> tileset;

	static Rect2 get_tile_src_rect(TileID id, TileRotation rot) noexcept;
};

#endif //KONKURENS_GAME_ROOM_RENDERER_H
