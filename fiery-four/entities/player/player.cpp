#include "player.h"

Player::Player() {
	Ref<Image> knight_image(memnew(Image));
	knight_image->load_from_file("assets/sprites/knight/Knight_Idle.png");

	if (!knight_image->empty()) {
		texture = Ref<Texture>(memnew(Texture));
		texture->create_from_image(knight_image);
	}
}

Vector2 Player::get_position() const {
	return position;
}

void Player::set_position(Vector2 position_new) {
	position = position_new;
}

void Player::update(float delta) {
	animation_timer += delta;		//itt nulla a current_frame egyelore
	if (animation_timer >= frame_duration) {
		animation_timer -= frame_duration;
		current_frame++;

		if (current_frame >= frame_count) {
			current_frame = 0;
		}
	}
}

void Player::render(Renderer* renderer, Vector2 room_offset, float tile_scale) {
	if (!texture.is_valid()) {
		return;
	}
	Rect2 source_rect(current_frame*100, 0, 100,100);
	Rect2 destination_rect(position.x, position.y, source_rect.get_size().width, source_rect.get_size().height);
	Transform2D tr;
	tr.set_rotation_and_scale(0.0f, Vector2(tile_scale, tile_scale));
	tr.set_origin(room_offset);
	renderer-> draw_texture_clipped_tr(tr, texture, source_rect,destination_rect);
}