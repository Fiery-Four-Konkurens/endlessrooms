#ifndef ANIMCONFIG_H
#define ANIMCONFIG_H

#include "../sfw.h"

class AnimConfig {
public:
	String idle_path;
	String walk_path;
	String attack_path;

	float idle_anim_duration;
	float walk_anim_duration;
	float attack_anim_duration;
	AnimConfig(const String &idlePath, const String &walkPath, const String &attackPath, float idleDuration, float walkDuration, float attackDuration);
};

#endif