/**
 * @file
 * @brief Slow projectiles, done as monsters.
**/

#pragma once

#include "beam.h"
#include "spl-cast.h"

ESpret cast_iood(Actor *caster, int pow, Bolt *beam,
                     float vx = 0, float vy = 0, int foe = MHITNOT,
                     bool fail = false, bool needs_tracer = true,
                     EMonsterType orb_type = MONS_ORB_OF_DESTRUCTION,
                     bool reacquire_target = false);
void cast_iood_burst(int pow, int power_level, coord_def target);
bool iood_act(Monster& mon, bool no_trail = false);
dice_def iood_damage(int pow, int dist, bool random = true);
