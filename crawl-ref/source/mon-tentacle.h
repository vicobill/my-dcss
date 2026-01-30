/**
 * @file
 * @brief Monster tentacle-related code.
**/

#pragma once

#include "monster-type.h"

class Monster;

bool mons_is_tentacle_head(EMonsterType mc);
bool mons_is_child_tentacle(EMonsterType mc);
bool mons_is_child_tentacle_segment(EMonsterType mc);
bool mons_is_solo_tentacle(EMonsterType mc);
bool mons_is_tentacle(EMonsterType mc);
bool mons_is_tentacle_segment(EMonsterType mc);
bool mons_is_tentacle_or_tentacle_segment(EMonsterType mc);

EMonsterType mons_tentacle_parent_type(const Monster* mons);
EMonsterType mons_tentacle_child_type(const Monster* mons);

bool mons_tentacle_adjacent(const Monster* parent, const Monster* child);
Monster& get_tentacle_head(const Monster& mon);

void move_solo_tentacle(Monster* tentacle);
void move_child_tentacles(Monster * kraken);
bool destroy_tentacles(Monster* head);
bool destroy_tentacle(Monster* head);

int mons_available_tentacles(Monster* head);
void mons_create_tentacles(Monster* head);
