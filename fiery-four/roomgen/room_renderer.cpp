#include "room_renderer.h"

RoomRenderer::RoomRenderer() {
    tileset = Ref<Texture>(memnew(Texture));
}

bool RoomRenderer::load_tileset(const String &path) {
    Ref<Image> src_img(memnew(Image));
    src_img->load_from_file(path);

    if (src_img->empty()) {
        return false;
    }

    // 96x384-es atlaszt építünk: a 4 forgatási irány (ROT_0..ROT_270) egymás alatt
    const int atlas_w = src_img->get_width();       // 96
    const int atlas_h = src_img->get_height() * 4;  // 384

    Ref<Image> atlas(memnew(Image));
    atlas->create(atlas_w, atlas_h, false, Image::FORMAT_RGBA8);

    // 3x3-as rács minden csempéjére legeneráljuk a 4 forgatott változatot
    for (int ty = 0; ty < 3; ++ty) {
        for (int tx = 0; tx < 3; ++tx) {
            const int base_x = tx * TILE_SIZE;
            const int base_y = ty * TILE_SIZE;

            for (int y = 0; y < TILE_SIZE; ++y) {
                for (int x = 0; x < TILE_SIZE; ++x) {
                    const Color c = src_img->get_pixel(base_x + x, base_y + y);

                    // ROT_0 (0 fok)
                    atlas->set_pixel(base_x + x, base_y + y, c);

                    // ROT_90 (90 fok óramutató járásával megegyezően)
                    atlas->set_pixel(base_x + (TILE_SIZE - 1 - y), (TILE_SIZE * 3) + base_y + x, c);

                    // ROT_180 (180 fok)
                    atlas->set_pixel(base_x + (TILE_SIZE - 1 - x), (TILE_SIZE * 6) + base_y + (TILE_SIZE - 1 - y), c);

                    // ROT_270 (270 fok)
                    atlas->set_pixel(base_x + y, (TILE_SIZE * 9) + base_y + (TILE_SIZE - 1 - x), c);
                }
            }
        }
    }

    // Texture alapból _flags = 0-val jön létre -> GL_NEAREST (Nearest Neighbour)
    tileset->create_from_image(atlas);
    return true;
}

Rect2 RoomRenderer::get_tile_src_rect(TileID id, TileRotation rot) noexcept {
    const int index = id;
    const float sx = static_cast<float>((index % 3) * TILE_SIZE);
    const float sy = static_cast<float>((index / 3) * TILE_SIZE + static_cast<int>(rot) * TILE_SIZE * 3);

    return Rect2(sx, sy, static_cast<float>(TILE_SIZE), static_cast<float>(TILE_SIZE));
}

void RoomRenderer::render(Renderer *renderer, const RoomLayout &layout, Vector2 offset) const {
	if (!tileset.is_valid()) {
		return;
	}

	constexpr float scale = static_cast<float>(TILE_SCALE);
	constexpr float scaled_size = static_cast<float>(TILE_SIZE * TILE_SCALE);

	for (int y = 0; y < ROOM_HEIGHT; ++y) {
		for (int x = 0; x < ROOM_WIDTH; ++x) {
			const Tile &tile = layout.tiles[y][x];
			const Vector2 pos(
					offset.x + x * scaled_size,
					offset.y + y * scaled_size);

			Transform2D tr;
			tr.set_rotation_and_scale(0.0f, Vector2(scale, scale));
			tr.set_origin(pos);


			// 1. réteg: Padló
			renderer->draw_texture_clipped_tr(
					tr,
					tileset,
					get_tile_src_rect(tile.floor, ROT_0),
					Rect2(0.0f, 0.0f, static_cast<float>(TILE_SIZE), static_cast<float>(TILE_SIZE)));

			// 2. réteg: Fal / Ajtó / Akadály
			if (tile.object != TILE_NONE) {
				renderer->draw_texture_clipped_tr(
						tr,
						tileset,
						get_tile_src_rect(tile.object, tile.rotation),
						Rect2(0.0f, 0.0f, static_cast<float>(TILE_SIZE), static_cast<float>(TILE_SIZE)));
			}
		}
	}
}