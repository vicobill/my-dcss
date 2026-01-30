/**
 * @file
 * @brief Monster explosion functionality.
**/

#pragma once

#include "killer-type.h"

class Monster;
struct Bolt;
struct DiceDef;

bool monster_explodes(const Monster &mons);
bool mon_explodes_on_death(EMonsterType mc);
DiceDef mon_explode_dam(EMonsterType mc, int hd);
void setup_spore_explosion(Bolt & beam, const Monster& origin);
bool explode_monster(Monster* mons, EKillerType killer, bool pet_kill);
DiceDef ball_lightning_damage(int hd, bool random = true);
DiceDef prism_damage(int hd, bool fully_powered);
