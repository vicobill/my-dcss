#pragma once

#include "coord-def.h"
#include "mon-attitude-type.h"
#include "spell-type.h"

#define CLONE_PRIMARY_KEY "mcloneorig"
#define CLONE_REPLICA_KEY "mclonedupe"

class Actor;
class Monster;

// Formerly in mon-stuff:
bool mons_clonable(const Monster* orig, bool needs_adjacent = true);
Monster *clone_mons(const Monster* orig, bool quiet = false,
                    bool* obvious = nullptr);

Monster *clone_mons(const Monster* orig, bool quiet,
                    bool* obvious, EMonAttitudeType mon_att,
                    Vector2Int place = Vector2Int());

int mons_summon_illusion_from(Monster* mons, Actor *foe,
                               ESpellType spell_cast = SPELL_NO_SPELL,
                               int card_power = -1, bool xom = false);

bool actor_is_illusion_cloneable(Actor *target);
