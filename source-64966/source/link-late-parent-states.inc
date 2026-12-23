/* Written by tools/state-order/check.py --write from gkmanifest.h and the
 * pinned OpenGOAL checkout: the state handlers that the compiled slice reads
 * before the state they come from exists. { type, state, handler, from type,
 * from state, handler }; type 0 is a state that is a global, not a method.
 * Handlers count from the exit field: exit code trans post enter event. */
static const struct source_late_link source_late_links[] =
{
	{ "money", "wait", 0, "eco-collectable", "wait", 0 }, /* exit <- exit */
	{ "money", "wait", 2, "eco-collectable", "wait", 2 }, /* trans <- trans */
	{ "money", "wait", 3, "eco-collectable", "wait", 3 }, /* post <- post */
	{ "money", "wait", 4, "eco-collectable", "wait", 4 }, /* enter <- enter */
	{ "money", "wait", 5, "eco-collectable", "wait", 5 }, /* event <- event */
	{ "money", "notice-blue", 0, "eco-collectable", "notice-blue", 0 }, /* exit <- exit */
	{ "money", "notice-blue", 2, "eco-collectable", "notice-blue", 2 }, /* trans <- trans */
	{ "money", "notice-blue", 3, "eco-collectable", "notice-blue", 3 }, /* post <- post */
	{ "money", "notice-blue", 4, "eco-collectable", "notice-blue", 4 }, /* enter <- enter */
	{ "money", "notice-blue", 5, "eco-collectable", "notice-blue", 5 }, /* event <- event */
	{ "money", "pickup", 0, "eco-collectable", "pickup", 0 }, /* exit <- exit */
	{ "money", "pickup", 2, "eco-collectable", "pickup", 2 }, /* trans <- trans */
	{ "money", "pickup", 3, "eco-collectable", "pickup", 3 }, /* post <- post */
	{ "money", "pickup", 4, "eco-collectable", "pickup", 4 }, /* enter <- enter */
	{ "money", "pickup", 5, "eco-collectable", "pickup", 5 }, /* event <- event */
	{ "crate", "special-contents-die", 2, "crate", "die", 2 }, /* trans <- trans */
	{ 0, "progress-coming-in", 3, 0, "progress-normal", 3 }, /* post <- post */
	{ 0, "progress-going-out", 3, 0, "progress-normal", 3 }, /* post <- post */
	{ "projectile-blue", "projectile-impact", 0, "projectile", "projectile-impact", 0 }, /* exit <- exit */
	{ "projectile-blue", "projectile-impact", 2, "projectile", "projectile-impact", 2 }, /* trans <- trans */
	{ "projectile-blue", "projectile-impact", 3, "projectile", "projectile-impact", 3 }, /* post <- post */
	{ "projectile-blue", "projectile-impact", 4, "projectile", "projectile-impact", 4 }, /* enter <- enter */
	{ "projectile-blue", "projectile-impact", 5, "projectile", "projectile-impact", 5 }, /* event <- event */
	{ "projectile-blue", "projectile-dissipate", 0, "projectile", "projectile-dissipate", 0 }, /* exit <- exit */
	{ "projectile-blue", "projectile-dissipate", 2, "projectile", "projectile-dissipate", 2 }, /* trans <- trans */
	{ "projectile-blue", "projectile-dissipate", 3, "projectile", "projectile-dissipate", 3 }, /* post <- post */
	{ "projectile-blue", "projectile-dissipate", 4, "projectile", "projectile-dissipate", 4 }, /* enter <- enter */
	{ "projectile-blue", "projectile-dissipate", 5, "projectile", "projectile-dissipate", 5 }, /* event <- event */
	{ "water-anim", "water-vol-idle", 0, "water-vol", "water-vol-idle", 0 }, /* exit <- exit */
	{ "water-anim", "water-vol-idle", 3, "water-vol", "water-vol-idle", 3 }, /* post <- post */
	{ "water-anim", "water-vol-idle", 4, "water-vol", "water-vol-idle", 4 }, /* enter <- enter */
	{ "dark-eco-pool", "water-vol-idle", 0, "water-anim", "water-vol-idle", 0 }, /* exit <- exit */
	{ "dark-eco-pool", "water-vol-idle", 3, "water-anim", "water-vol-idle", 3 }, /* post <- post */
	{ "dark-eco-pool", "water-vol-idle", 4, "water-anim", "water-vol-idle", 4 }, /* enter <- enter */
	{ 0, "level-hint-ambient-sound", 5, 0, "level-hint-sidekick", 5 }, /* event <- event */
	{ 0, "cam-voicebox", 1, 0, "cam-string", 1 }, /* code <- code */
	{ 0, "cam-voicebox", 4, 0, "cam-string", 4 }, /* enter <- enter */
	{ 0, "cam-voicebox", 5, 0, "cam-string", 5 }, /* event <- event */
	{ 0, "target-stance-look-around", 0, 0, "target-stance", 0 }, /* exit <- exit */
	{ 0, "target-stance-look-around", 2, 0, "target-stance", 2 }, /* trans <- trans */
	{ 0, "target-stance-look-around", 4, 0, "target-stance", 4 }, /* enter <- enter */
	{ 0, "target-swim-jump-jump", 1, 0, "target-jump", 1 }, /* code <- code */
	{ 0, "target-swim-jump-jump", 4, 0, "target-jump", 4 }, /* enter <- enter */
	{ 0, "target-swim-jump-jump", 5, 0, "target-jump", 5 }, /* event <- event */
	{ "buzzer", "pickup", 0, "eco-collectable", "pickup", 0 }, /* exit <- exit */
	{ "buzzer", "pickup", 2, "eco-collectable", "pickup", 2 }, /* trans <- trans */
	{ "buzzer", "pickup", 3, "eco-collectable", "pickup", 3 }, /* post <- post */
	{ 0, "target-pole-flip-up", 0, 0, "target-pole-cycle", 0 }, /* exit <- exit */
	{ 0, "target-pole-flip-forward", 0, 0, "target-pole-cycle", 0 }, /* exit <- exit */
	{ 0, "target-edge-grab-jump", 0, 0, "target-edge-grab", 0 }, /* exit <- exit */
	{ 0, "target-edge-grab-off", 0, 0, "target-edge-grab", 0 }, /* exit <- exit */
	{ 0, "target-swim-jump", 4, 0, "target-swim-stance", 4 }, /* enter <- enter */
	{ "fuel-cell", "pickup", 0, "eco-collectable", "pickup", 0 }, /* exit <- exit */
	{ "fuel-cell", "pickup", 5, "eco-collectable", "pickup", 5 }, /* event <- event */
};
