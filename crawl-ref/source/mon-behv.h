/**
 * @file
 * @brief Monster behaviour functions.
**/

#pragma once

#include <vector>

#include "beh-type.h"
#include "coord-def.h"
#include "enum.h"
#include "mon-attitude-type.h"

#define MON_SPELL_USABLE_KEY "mon_spell_usable"

class Actor;

enum mon_event_type
{
    ME_EVAL,                            // 0, evaluate monster AI state
    ME_DISTURB,                         // noisy
    ME_ANNOY,                           // annoy at range
    ME_ALERT,                           // alert to presence
    ME_WHACK,                           // physical attack
    ME_SCARE,                           // frighten monster
    ME_CORNERED,                        // cannot flee
};

class Monster;
struct Vector2Int;

void behaviour_event(Monster* mon, mon_event_type event_type,
                     const Actor *agent = 0, Vector2Int src_pos = Vector2Int(),
                     bool allow_shout = true);

// This function is somewhat low level; you should probably use
// behaviour_event(mon, ME_EVAL) instead.
void handle_behaviour(Monster* mon);

beh_type attitude_creation_behavior(EMonAttitudeType att);

void make_mons_stop_fleeing(Monster* mon);

void make_mons_leave_level(Monster* mon);

bool monster_needs_los(const Monster* mons);
bool monster_los_is_valid(const Monster* mons, const Vector2Int &p);
bool monster_los_is_valid(const Monster* mons, const Actor* targ);

void shake_off_monsters(const Actor* target);

void set_nearest_monster_foe(Monster* mon, bool near_player = false);

vector<Monster *> find_allies_targeting(const Actor &a);
bool is_ally_target(const Actor &a);

void mons_end_withdraw_order(Monster& mons);
