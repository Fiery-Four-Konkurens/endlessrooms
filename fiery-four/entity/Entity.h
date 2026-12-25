#ifndef ENTITY_H
#define ENTITY_H

#include "../sfw.h"
#include "EntityConfig.h"
#include "../roomgen/room_layout.h"

class Entity{
public:
	Entity(const EntityConfig& config);
	virtual ~Entity() = default;
	Vector2 get_position() const;

	void set_position(Vector2 new_position);
	virtual void update(float delta);
	void render(Renderer* renderer, Vector2 room_offset, float tile_scale);

	Rect2 get_hitbox() const;
	void set_room_layout(const RoomLayout& layout);

private:
	enum class AnimationState {
		IDLE,
		WALK,
		ATTACK_1,
		DEATH
	};
	AnimationState current_state = AnimationState::IDLE;
	void change_state(AnimationState new_state);
	bool can_move_to(Vector2 new_position,
					 Vector2* collision_normal = nullptr) const;

	EntityConfig config;
	int current_hp= config.health_points;
	float move_speed = config.move_speed;
	float attack_range = config.attack_range;
	Ref<Texture> idle_texture;
	Ref<Texture> walk_texture;
	Ref<Texture> attack_texture;
	Ref<Texture> current_texture;
	float idle_anim_duration = config.anim_config.idle_anim_duration;
	float walk_anim_duration = config.anim_config.walk_anim_duration;
	float attack_anim_duration = config.anim_config.attack_anim_duration;
	int current_frame = 0;
	int current_frame_count = 0;
	Vector2 position{0.0f, 0.0f};
	float animation_timer = 0.0f;
	float current_frame_duration = 0.0f;
	bool is_facing_left=false;
	bool is_walking=false;
	bool is_attacking=false;
	const RoomLayout* room_layout = nullptr;
	bool intersects_wall(const Rect2& hitbox, int x, int y) const;
	bool intersects_obstacle(const Rect2& hitbox, int x, int y,
							 Vector2* collision_normal) const;


protected:
	void handle_movement(float delta, Vector2 direction);
	void attack();
};


#endif