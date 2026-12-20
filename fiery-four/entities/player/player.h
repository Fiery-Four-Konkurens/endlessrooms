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
	enum class AnimationState {
		IDLE,
		WALK,
		ATTACK_1,
		ATTACK_2,
		ATTACK_3,
		BLOCK,
		HURT,
		DEATH
	};
	AnimationState current_state = AnimationState::IDLE;
	void change_state(AnimationState new_state);

	float speed = 100.0f;
	Ref<Texture> idle_texture;
	Ref<Texture> walk_texture;
	Ref<Texture> current_texture;
	int idle_frame_count = 6;
	int walk_frame_count = 8;
	int current_frame = 0;
	int current_frame_count = 0;
	Vector2 position{0.0f, 0.0f};
	float animation_timer = 0.0f;
	float frame_duration = 0.15f;
	bool is_facing_left=false;
	bool is_walking=false;
	void handle_movement(float delta);
};


#endif