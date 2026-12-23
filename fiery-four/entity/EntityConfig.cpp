#include "EntityConfig.h"

EntityConfig::EntityConfig(int hp, float moveSpeed,
						   float attackSpeed, int damage,int attackRange, AnimConfig animConfig):
	health_points(hp),
	move_speed(moveSpeed),
	attack_speed(attackSpeed),
	damage_points(damage),
	attack_range(attackRange),
	anim_config(animConfig)
{}