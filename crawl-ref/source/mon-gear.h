/**
 * @file
 * @brief Monsters' initial equipment.
**/

#pragma once

#include "item-def.h"
#include "monster-type.h"

class Monster;

void give_specific_item(Monster* mon, const item_def& tpl);
void give_specific_item(Monster* mon, int thing);
void give_item(Monster *mon, int level_number, bool mons_summoned);
int make_mons_weapon(EMonsterType mtyp, int level, bool melee_only = false);
void give_weapon(Monster *mon, int level_number);
int make_mons_armour(EMonsterType mtyp, int level);
void give_armour(Monster *mon, int level_number);
void give_shield(Monster *mon);
void view_monster_equipment(Monster* mon);

void give_apostle_equipment(Monster* apostle);
