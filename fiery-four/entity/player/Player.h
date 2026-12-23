#ifndef PLAYER_H
#define PLAYER_H

#include "../Entity.h"

class Player : public Entity {
public:
	Player(const EntityConfig& config);
	void update(float delta) override;
};

#endif