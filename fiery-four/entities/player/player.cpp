#include "player.h"

Player::Player() {
	Ref<Image> knight_idle_image(memnew(Image));
	knight_idle_image->load_from_file("assets/sprites/knight/Knight_Idle.png");

	if (!knight_idle_image->empty()) {
		idle_texture = Ref<Texture>(memnew(Texture));
		idle_texture->create_from_image(knight_idle_image);
	}

	Ref<Image> knight_walk_image(memnew(Image));
	knight_walk_image->load_from_file("assets/sprites/knight/Knight_Walk.png");

	if (!knight_walk_image->empty()) {
		walk_texture = Ref<Texture>(memnew(Texture));
		walk_texture->create_from_image(knight_walk_image);
	}

	current_texture = idle_texture; //A render kikopne magabol a current_texture isvalid miatt, ha ez nem lenne itt
}

Vector2 Player::get_position() const {
	return position;
}

void Player::set_position(Vector2 position_new) {
	position = position_new;
}

void Player::update(float delta) {

	handle_movement(delta);
	change_state(is_walking ? AnimationState::WALK : AnimationState::IDLE);

	animation_timer += delta;		//itt nulla a current_frame egyelore
	if (animation_timer >= frame_duration) {
		animation_timer -= frame_duration;
		current_frame++;

		if (current_frame >= current_frame_count) {
			current_frame = 0;
		}
	}
}

void Player::handle_movement(float delta) {
	is_walking=false;
	Vector2 direction(0.0f, 0.0f);

	Input* input = Input::get_singleton();

	if (input->is_key_pressed(KEY_W)) {
		direction.y -= 1.0f;
	}
	if (input->is_key_pressed(KEY_D)) {
		is_facing_left=false;
		direction.x += 1.0f;
	}
	if (input->is_key_pressed(KEY_S)) {
		direction.y += 1.0f;
	}
	if (input->is_key_pressed(KEY_A)) {
		is_facing_left=true;
		direction.x -= 1.0f;
	}

	is_walking = (direction.x != 0.0f || direction.y != 0.0f);

	position += direction * speed * delta;
}

void Player::change_state(AnimationState new_state) {
	if (new_state == current_state) {
		return;
	}
	current_state = new_state;
	current_frame = 0;
	animation_timer = 0.0f;

	switch (current_state) {
		case AnimationState::IDLE:
			current_frame_count=idle_frame_count; current_texture = idle_texture; break;
		case AnimationState::WALK:
			current_frame_count=walk_frame_count; current_texture = walk_texture; break;
		default:
			current_frame_count=idle_frame_count;  break;
	}
}

void Player::render(Renderer* renderer, Vector2 room_offset, float tile_scale) {


	if (!current_texture.is_valid()) {
		return;
	}

	Rect2 source_rect(current_frame*100, 0, 100,100);
	Rect2 destination_rect(0,0, source_rect.get_size().width, source_rect.get_size().height);

	Vector2 origin = room_offset + position * tile_scale;
	float scale_x = tile_scale;

	if (is_facing_left) {
		scale_x = -tile_scale;
		origin.x += 100.0f * tile_scale;
	}
	Transform2D tr;

	tr.set_rotation_and_scale(0.0f, Vector2(scale_x, tile_scale));
	tr.set_origin(origin);
	renderer-> draw_texture_clipped_tr(tr, current_texture, source_rect,destination_rect);
}