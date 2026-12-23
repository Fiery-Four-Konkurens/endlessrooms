#ifndef ENTITYCONFIG_H
#define ENTITYCONFIG_H

#include "AnimConfig.h"

class EntityConfig {
public:
	EntityConfig(
		int hp,
		float moveSpeed,
		float attackSpeed,
		int damage,
		int attackRange,
		AnimConfig animConfig
	);

	int health_points;
	float move_speed;
	float attack_speed;
	int damage_points;
	int attack_range;

	AnimConfig anim_config;
};

#endif