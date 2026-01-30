/**
 * @file
 * @brief Functions for letting the player adjust letter assignments.
 **/

#pragma once

#include "object-selector-type.h"

struct ItemDef;

void adjust();
void adjust_item(int selector = OSEL_ANY, ItemDef* to_adjust = nullptr);
void swap_inv_slots(ItemDef& to_adjust, int new_letter, bool verbose);
