
#pragma once

#include "spl-cast.h"
#include "transformation.h"

// Maximum amount of slaying you can stack with fugue
const int FUGUE_MAX_STACKS = 7;

class Actor;

ESpret cast_deaths_door(int pow, bool fail);
void remove_ice_armour();
ESpret ice_armour(int pow, bool fail);

void fiery_armour();

int harvest_corpses(const Actor &harvester,
                    bool dry_run = false, bool defy_god = false);
ESpret corpse_armour(int pow, bool fail);

ESpret cast_revivification(int pow, bool fail);

ESpret cast_swiftness(int power, bool fail);

int cast_selective_amnesia(const string &pre_msg = "");

int silence_min_range(int pow);
int silence_max_range(int pow);
ESpret cast_silence(int pow, bool fail = false);

ESpret cast_fugue_of_the_fallen(int pow, bool fail);
void do_fugue_wail(const Vector2Int pos);

int liquefaction_max_range(int pow);
ESpret cast_liquefaction(int pow, bool fail);

bool jinxbite_targets_available();
ESpret cast_jinxbite(int pow, bool fail);

ESpret cast_confusing_touch(int power, bool fail);

ESpret cast_detonation_catalyst(bool fail);
