/**
 * @file
 * @brief Item creation routines.
**/

#pragma once

#include "item-prop-enum.h"
#include "spl-util.h"

static const int NO_AGENT = -1;

// ItemDef::plus is a short
constexpr short GOOD_STAT_RING_PLUS = 6;
constexpr short GOOD_RING_PLUS = 4;

int create_item_named(string name, Vector2Int pos, string *error);

int items(bool allow_uniques, EObjectClassType force_class, int force_type,
          int item_level, int force_ego = 0, int agent = NO_AGENT,
          string custom_name = "",
          CrawlHashTable const *fixed_props = nullptr);

void item_colour(ItemDef &item);

jewellery_type get_random_ring_type();
jewellery_type get_random_amulet_type();
short determine_jewellery_plus(int subtype);

misc_item_type get_misc_item_type(int force_type, bool exclude = true);
void item_set_appearance(ItemDef &item);

bool is_weapon_brand_ok(int type, int brand, bool strict);
bool is_armour_brand_ok(int type, int brand, bool strict);
bool is_missile_brand_ok(int type, int brand, bool strict);

int determine_nice_weapon_plusses(int item_level);
EBrandType determine_weapon_brand(const ItemDef& item, int item_level);

void set_artefact_brand(ItemDef &item, int brand);

bool got_curare_roll(const int item_level);
void reroll_brand(ItemDef &item, int item_level);
bool item_has_invalid_brand(const ItemDef& item);

void generate_wand_item(ItemDef& item, int force_type, int item_level);
bool is_high_tier_wand(int type);

ESpellType choose_parchment_spell(int item_level, spschool school = spschool::none,
                                  int fixed_spell_level = 0);

void lucky_upgrade_item(ItemDef& item);

void drop_net_at(const Vector2Int& pos);

armour_type pick_random_aux_armour_type();
armour_type pick_random_shield_type();
armour_type pick_random_body_armour_type(int item_level);

void squash_plusses(int item_slot);
#if defined(DEBUG_DIAGNOSTICS) || defined(DEBUG_TESTS)
void makeitem_tests();
#endif
