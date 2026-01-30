/**
 * @file
 * @brief Monster polymorph and mimic functions.
**/

#pragma once

#include "item-def.h"
#include "libutil.h" // always_true

class Monster;

bool base_feature_is_mimic_at(coord_def c);
bool current_feature_is_mimic_at(coord_def c);
item_def* item_mimic_at(const coord_def &c);
bool mimic_at(const coord_def &c);

#define ORIGINAL_TYPE_KEY "original_type"
const string POLY_SET_KEY = "poly_set";

enum poly_power_type
{
    PPT_LESS,
    PPT_MORE,
    PPT_SAME,
    PPT_SLIME,
};

void monster_drop_things(
    Monster* mons,
    bool mark_item_origins = false,
    bool (*suitable)(const item_def& item) = always_true<const item_def &>);

void change_monster_type(Monster* mons, EMonsterType targetc, bool do_seen=true);
void init_poly_set(Monster *mons);
bool monster_polymorph(Monster* mons, EMonsterType targetc,
                       poly_power_type power = PPT_SAME);

void slimify_monster(Monster* mons);
bool mon_can_be_slimified(const Monster* mons);
