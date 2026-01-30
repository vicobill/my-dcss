/**
 * @file
 * @brief Monster passive line-of-sight enchantment functionality.
**/

#pragma once

#include "duration-type.h"
#include "enchant-type.h"

#define PHALANX_BARRIER_KEY "phalanx_barrier"
#define TORPOR_SLOWED_KEY "torpor_slowed"
#define OPHAN_MARK_KEY "ophan_mark"

class MonEnchant;

enum EnchAuraType
{
    AURA_NO,            // Not from an aura effect
    AURA_FRIENDLY,      // From a friendly aura effect
    AURA_HOSTILE,       // From a hostile aura effect
};

bool mons_has_aura(const Monster& mon);
bool mons_has_aura_of_type(const Monster& mon, EEnchantType type);
bool mons_has_aura_of_type(const Monster& mon, EDurationType type);

bool aura_is_active(const Monster& affected, EEnchantType type);
bool aura_is_active_on_player(string player_key);

void mons_update_aura(const Monster& mon);
