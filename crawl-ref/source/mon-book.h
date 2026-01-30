/**
 * @file
 * @brief Monster spellbook functions, types, and globals.
**/

#pragma once

#include <vector>

#include "defines.h"
#include "enum.h"
#include "externs.h"
#include "mon-mst.h"

struct mon_spellbook
{
    mon_spellbook_type type;
    vector<MonSpellSlot> spells;
};

mon_spellbook_type get_spellbook(const MonsterInfo &mon);
vector<MonSpellSlot> get_unique_spells(const MonsterInfo &mon,
                               EMonSpellSlotFlags flags = MON_SPELL_NO_FLAGS);
