#pragma once

#include <vector>

#include "enum.h"
#include "player.h"
#include "spl-util.h"

using std::vector;

bool is_holy_item(const item_def& item, bool calc_unid = true);
bool is_potentially_evil_item(const item_def& item, bool calc_unid = true);
bool is_evil_item(const item_def& item, bool calc_unid = true);
bool is_unclean_item(const item_def& item, bool calc_unid = true);
bool is_chaotic_item(const item_def& item, bool calc_unid = true);
bool is_hasty_item(const item_def& item, bool calc_unid = true);
bool is_wizardly_item(const item_def& item, bool calc_unid = true);
bool is_evil_brand(int brand);
bool is_chaotic_brand(int brand);
bool is_hasty_brand(int brand);
bool is_evil_spell(ESpellType spell);
bool is_unclean_spell(ESpellType spell);
bool is_chaotic_spell(ESpellType spell);
bool is_hasty_spell(ESpellType spell);
vector<conduct_type> item_conducts(const item_def &item);
bool god_hates_item(const item_def &item);
bool god_likes_item_type(const item_def &item, EGodType which_god);
bool god_despises_item(const item_def &item, EGodType which_god);
