/**
 * @file
 * @brief Divine retribution.
**/

#pragma once

#include "god-type.h"

bool divine_retribution(EGodType god, bool no_bonus = false, bool force = false);
void reduce_xp_penance(EGodType god, int amount);

void gozag_incite(Monster *mon);
void gozag_abandon_shops_on_level();
void lucy_check_meddling();
