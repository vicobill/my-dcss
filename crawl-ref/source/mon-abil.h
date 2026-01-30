/**
 * @file
 * @brief Monster abilities.
**/

#pragma once

#include "killer-type.h"
#include "mon-poly.h"

#define BORIS_ORB_KEY "boris orb key"

#define NOBODY_MEMORIES_KEY "nobody_memories"
#define NOBODY_MAX_MEMORIES 3
#define NOBODY_RECOVERY_KEY "nobody_recovery"

#define TESSERACT_SPAWN_COUNTER_KEY "tesseract_spawn_count"
#define TESSERACT_SPAWN_TIMER_KEY "tesseract_spawn_timer"

#define SLYMDRA_FAKE_HEADS_KEY "slymdra_fake_heads"
#define SLYMDRA_SLIMES_EATEN_KEY "slymdra_slimes_eaten"

class Actor;
class Monster;
struct Bolt;

bool mon_special_ability(Monster* mons);

void draconian_change_colour(Monster* drac);

void boris_covet_orb(Monster* boris);

bool ugly_thing_mutate(Monster& ugly, bool force = true);
bool slime_creature_polymorph(Monster& slime, poly_power_type power = PPT_SAME);
void merge_ench_durations(Monster& initial, Monster& merge_to, bool usehd = false);
bool slymdra_polymorph(Monster& slimedra, poly_power_type power = PPT_SAME);
void slymdra_scale_hp(Monster& slymdra);

bool lost_soul_revive(Monster& mons, killer_type killer);

void treant_release_fauna(Monster& mons);
void check_grasping_roots(Actor& act, bool quiet = false);

void seismosaurus_egg_hatch(Monster* mons);
bool egg_is_incubating(const Monster& egg);

void initialize_nobody_memories(Monster& nobody);
bool pyrrhic_recollection(Monster& nobody);

void solar_ember_blast();

void activate_tesseracts();
void tesseract_action(Monster& mon);
