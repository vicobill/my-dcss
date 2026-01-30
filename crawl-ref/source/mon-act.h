/**
 * @file
 * @brief Monsters doing stuff (monsters acting).
**/

#pragma once

#include <map>

#include "coord-def.h"

using std::pair;

class Monster;
struct Bolt;

class MonsterActionQueueCompare
{
public:
    bool operator() (pair<Monster*, int> m1, pair<Monster*, int> m2)
    {
        return m1.second < m2.second;
    }
};

void mons_set_just_seen(Monster *mon);
void mons_reset_just_seen();
void print_mons_left_view_messages();

bool mon_can_move_to_pos(const Monster* mons, const Vector2Int& delta,
                         bool just_check = false);

bool handle_throw(Monster* mons, Bolt &beem, bool teleport, bool check_only,
                  bool force = false);

void handle_monsters(bool with_noise = false);
void handle_monster_move(Monster* mon);

void queue_monster_for_action(Monster* mons);

void clear_monster_flags();

bool mon_enemies_around(const Monster* mons);
void seen_monsters_react();
