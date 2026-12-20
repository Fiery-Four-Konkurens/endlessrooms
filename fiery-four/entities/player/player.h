#ifndef PLAYER_H
#define PLAYER_H

#include "../../sfw.h"


class Player {
public:
	Player();
	Vector2 get_position() const;

	void set_position(Vector2 new_position);
	void update(float delta);
	void render(Renderer* renderer, Vector2 room_offset, float tile_scale);

private:
	float speed = 1.0f;
	Ref<Texture> texture;
	Vector2 position{0.0f, 0.0f};
	int current_frame = 0;
	int frame_count = 6;
	float animation_timer = 0.0f;
	float frame_duration = 0.15f;
};

#endif