#include "AnimConfig.h"

AnimConfig::AnimConfig(
	const String& idlePath,
	const String& walkPath,
	const String& attackPath,
	float idleDuration,
	float walkDuration,
	float attackDuration
)
	: idle_path(idlePath),
	  walk_path(walkPath),
	  attack_path(attackPath),
	  idle_anim_duration(idleDuration),
	  walk_anim_duration(walkDuration),
	  attack_anim_duration(attackDuration) {
}