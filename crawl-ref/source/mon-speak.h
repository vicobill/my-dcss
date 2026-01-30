/**
 * @file
 * @brief Functions to handle speaking monsters
**/

#pragma once

#include "mpr.h"

void maybe_mons_speaks(Monster* mons);
bool mons_speaks(Monster* mons);
bool mons_speaks_msg(Monster* mons, const string &msg,
                     const msg_channel_type def_chan = MSGCH_TALK,
                     const bool silence = false);
bool invalid_msg(const Monster &mon, string msg);
