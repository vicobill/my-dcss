/**
 * @file
 * @brief Functions for gods blessing followers.
**/

#pragma once

#include "player.h"

bool bless_follower(Monster* follower = nullptr,
                    EGodType god = you.religion,
                    bool force = false);
