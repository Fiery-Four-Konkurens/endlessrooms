#include "Entity.h"

Entity::Entity(const EntityConfig& config)
	: config(config){

	Ref<Image> idle_image(memnew(Image));
	idle_image->load_from_file(config.anim_config.idle_path);

	if (!idle_image->empty()) {
		idle_texture = Ref<Texture>(memnew(Texture));
		idle_texture->create_from_image(idle_image);
	}

	Ref<Image> walk_image(memnew(Image));
	walk_image->load_from_file(config.anim_config.walk_path);

	if (!walk_image->empty()) {
		walk_texture = Ref<Texture>(memnew(Texture));
		walk_texture->create_from_image(walk_image);
	}

	Ref<Image> attack_image(memnew(Image));
	attack_image->load_from_file(config.anim_config.attack_path);

	if (!attack_image->empty()) {
		attack_texture = Ref<Texture>(memnew(Texture));
		attack_texture->create_from_image(attack_image);
	}

	change_state(current_state); //A render kikopne magabol a current_texture isvalid miatt, ha ez nem lenne itt
}

Vector2 Entity::get_position() const {
	return position;
}

void Entity::set_position(Vector2 position_new) {
	position = position_new;
}

void Entity::update(float delta) {

	animation_timer += delta;

	if (animation_timer >= current_frame_duration) {
		animation_timer -= current_frame_duration;
		current_frame++;
	}


	if (!is_attacking)
		change_state(is_walking ? AnimationState::WALK
								: AnimationState::IDLE);

	if (current_frame >= current_frame_count) {
		if (current_state == AnimationState::ATTACK_1) {
			change_state(AnimationState::IDLE);
			is_attacking = false;
		}
		current_frame = 0;
	}
}

void Entity::handle_movement(float delta, Vector2 direction) {
	is_walking = false;

	if (is_attacking)
		return;

	if (direction.x != 0.0f) {
		is_facing_left = (direction.x < 0.0f);
	}

	is_walking = (direction.x != 0.0f || direction.y != 0.0f);

	Vector2 movement = direction * move_speed * delta;
	Vector2 collision_normal(0.0f, 0.0f);

	if (can_move_to(position + movement, &collision_normal)) {
		position += movement;
	}
	else if (collision_normal.length_squared() > 0.0f) {
		float dot = movement.dot(collision_normal);

		if (dot < 0.0f) {
			movement -= collision_normal * dot;
		}

		if (can_move_to(position + movement)) {
			position += movement;
		}
	}
}

void Entity::attack() {
	if (is_attacking)
		return;

	is_attacking = true;
	change_state(AnimationState::ATTACK_1);
}

void Entity::change_state(AnimationState new_state) {
	if (new_state == current_state && current_texture.is_valid()) {
		return;
	}
	current_state = new_state;
	current_frame = 0;
	animation_timer = 0.0f;

	switch (current_state) {
		case AnimationState::IDLE:
			current_frame_count=idle_texture->get_size().width/100;
			current_texture = idle_texture;
			current_frame_duration = idle_anim_duration/current_frame_count;
			break;
		case AnimationState::WALK:
			current_frame_count=walk_texture->get_size().width/100;
			current_texture = walk_texture;
			current_frame_duration = walk_anim_duration/current_frame_count;
			break;
		case AnimationState::ATTACK_1:
			current_frame_count=attack_texture->get_size().width/100;
			current_texture = attack_texture;
			current_frame_duration = attack_anim_duration/current_frame_count;
			break;
		default:
			//Passz teso, kosd fel magad
			break;
	}
}

void Entity::render(Renderer* renderer, Vector2 room_offset, float tile_scale) {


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

Rect2 Entity::get_hitbox() const {
	return Rect2(
		position.x + 42.0f,
		position.y + 42.0f,
		16.0f,
		16.0f
	);
}

void Entity::set_room_layout(const RoomLayout& layout) {
	room_layout = &layout;
}

bool Entity::can_move_to(
	Vector2 new_position,
	Vector2* collision_normal
) const {

	if (collision_normal != nullptr) {
		*collision_normal = Vector2(0.0f, 0.0f);
	}

	if (room_layout == nullptr)
		return false;

	Rect2 hitbox = get_hitbox();

	hitbox.position += new_position - position;

	int left = Math::floor(hitbox.position.x / TILE_SIZE);
	int top = Math::floor(hitbox.position.y / TILE_SIZE);

	int right = Math::ceil(
		(hitbox.position.x + hitbox.size.x) / TILE_SIZE
	) - 1;

	int bottom = Math::ceil(
		(hitbox.position.y + hitbox.size.y) / TILE_SIZE
	) - 1;

	for (int y = top; y <= bottom; y++) {
		for (int x = left; x <= right; x++) {
			if (intersects_wall(hitbox, x, y) || intersects_obstacle(hitbox, x, y, collision_normal)) {
				return false;
			}
		}
	}

	return true;
}

bool Entity::intersects_wall(const Rect2& hitbox, int x, int y) const {
	if (x < 0 || x >= ROOM_WIDTH ||
		y < 0 || y >= ROOM_HEIGHT)
		return true;

	const Tile& tile = room_layout->tiles[y][x];

	if (!tile.isWall())
		return false;

	constexpr float thickness = 13.0f;
	constexpr float size = TILE_SIZE;

	float px = x * size;
	float py = y * size;

	Rect2 walls[4] = {
		Rect2(px, py, size, thickness),                   // Felső
		Rect2(px + size - thickness, py, thickness, size), // Jobb
		Rect2(px, py + size - thickness, size, thickness), // Alsó
		Rect2(px, py, thickness, size)                    // Bal
	};

	int rotation = static_cast<int>(tile.rotation);

	if (hitbox.intersects(walls[rotation]))
		return true;

	if (tile.object == WALL_CORNER) {
		return hitbox.intersects(walls[(rotation + 3) % 4]);
	}

	return false;
}

bool Entity::intersects_obstacle(const Rect2& hitbox, int x, int y,
						 Vector2* collision_normal) const {
	if (x < 0 || x >= ROOM_WIDTH ||
		y < 0 || y >= ROOM_HEIGHT)
		return false;

	const Tile& tile = room_layout->tiles[y][x];

	float radius = tile.getObstacleRadius();

	if (radius <= 0.0f)
		return false;

	Vector2 center(
		x * TILE_SIZE + TILE_SIZE / 2.0f,
		y * TILE_SIZE + TILE_SIZE / 2.0f
	);

	float entity_radius = 8.0f;

	Vector2 difference = hitbox.get_center() - center;

	float combined_radius = radius + entity_radius;

	if (difference.length_squared() >= combined_radius * combined_radius)
		return false;

	if (collision_normal != nullptr) {
		Vector2 normal = get_hitbox().get_center() - center;
		*collision_normal = normal.normalized();
	}

	return true;
}