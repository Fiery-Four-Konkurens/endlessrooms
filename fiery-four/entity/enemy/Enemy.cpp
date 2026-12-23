#include "Enemy.h"

Enemy::Enemy(const EntityConfig& config)
	: Entity(config) {
}

void Enemy::update(float delta) {
	Vector2 direction(0.0f, 0.0f);

	if (target != nullptr) {
		direction = target->get_position() - get_position();

		float distance = direction.length();

		if (distance <= attack_range) {
			attack();
			direction = Vector2(0.0f, 0.0f);
		}
		else {
			direction = direction.normalized();
		}
	}

	handle_movement(delta, direction);

	Entity::update(delta);
}

void Enemy::set_target(const Entity& entity) {
	target = &entity;
}