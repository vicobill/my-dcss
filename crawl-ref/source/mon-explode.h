/**
 * @file
 * @brief Monster explosion functionality.
**/

#pragma once

#include "killer-type.h"

class Monster;
struct Bolt;
struct dice_def;

bool monster_explodes(const Monster &mons);
bool mon_explodes_on_death(EMonsterType mc);
dice_def mon_explode_dam(EMonsterType mc, int hd);
void setup_spore_explosion(Bolt & beam, const Monster& origin);
bool explode_monster(Monster* mons, killer_type killer, bool pet_kill);
dice_def ball_lightning_damage(int hd, bool random = true);
dice_def prism_damage(int hd, bool fully_powered);
