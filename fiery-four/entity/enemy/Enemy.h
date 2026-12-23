#ifndef ENEMY_H
#define ENEMY_H

#include "../Entity.h"

class Enemy : public Entity {
public:
	Enemy(const EntityConfig& config);
	void update(float delta) override;
	void set_target(const Entity& entity);

private:
	const Entity* target = nullptr;
	float attack_range = 24.0f;
};

#endif