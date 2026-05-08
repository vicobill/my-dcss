/**
 * @file
 * @brief 物品与神祇相关的属性和判断函数。
 * @details 提供了一系列函数，用于判断物品是否属于某种神祇所偏好或厌恶的类别
 *          （如神圣、邪恶、不洁、混沌等），以及神祇对物品的态度。
 */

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
bool is_evil_spell(spell_type spell);
bool is_unclean_spell(spell_type spell);
bool is_chaotic_spell(spell_type spell);
bool is_hasty_spell(spell_type spell);
vector<conduct_type> item_conducts(const item_def &item);
bool god_hates_item(const item_def &item);
bool god_likes_item_type(const item_def &item, god_type which_god);
bool god_despises_item(const item_def &item, god_type which_god);
