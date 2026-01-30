/**
 * @file
 * @brief Spell miscast class.
**/

#pragma once

#include "spl-util.h"

// scale miscast severity
const int MISCAST_DIVISOR = 9;

// cutoff for getting a miscast
const int MISCAST_THRESHOLD = 150;

enum class miscast_source
{
    hell_effect,
    melee,
    spell,
    wizard,
    deck,
    god
};

class Actor;

struct miscast_source_info
{
    // The source of the miscast
    miscast_source source;
    // If source == miscast_source::god, the god the miscast was created by
    EGodType god;
};


void miscast_effect(ESpellType spell, int fail);
void miscast_effect(Actor& target, Actor* source, miscast_source_info mc_info,
                    spschool school, int level, int fail, string cause);
