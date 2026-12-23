#include "Player.h"

Player::Player(const EntityConfig& config)
	: Entity(config) {
}

void Player::update(float delta) {
	Input* input = Input::get_singleton();
	Vector2 direction(0.0f, 0.0f);

	if (input->is_key_pressed(KEY_W)) {
		direction.y -= 1.0f;
	}
	if (input->is_key_pressed(KEY_S)) {
		direction.y += 1.0f;
	}
	if (input->is_key_pressed(KEY_A)) {
		direction.x -= 1.0f;
	}
	if (input->is_key_pressed(KEY_D)) {
		direction.x += 1.0f;
	}
	if (input->is_mouse_button_pressed(BUTTON_LEFT)) {
		attack();
	}
	handle_movement(delta, direction);

	Entity::update(delta);
}