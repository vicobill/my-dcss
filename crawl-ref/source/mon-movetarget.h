#pragma once

#include "coord-def.h"
#include <vector>

using std::vector;

#define PACIFY_LEAVE_FAIL_KEY "pacify_leave_fail"

class Monster;

bool target_is_unreachable(Monster* mon);
bool try_pathfind(Monster* mon);
void check_wander_target(Monster* mon, bool isPacified = false);
void set_random_target(Monster* mon);
void set_random_slime_target(Monster* mon);
bool find_merfolk_avatar_water_target(Monster* mon);
bool mons_path_to_nearest_level_exit(Monster* mon);
bool pacified_leave_level(Monster* mon);

bool can_go_straight(const Monster* mon, const Vector2Int& p1,
                     const Vector2Int& p2);
