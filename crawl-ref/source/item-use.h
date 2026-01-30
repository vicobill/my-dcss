/**
 * @file
 * @brief Functions for making use of inventory items.
**/

#pragma once

#include <functional>
#include <string>

#include "enum.h"
#include "equipment-slot.h"
#include "item-prop-enum.h"
#include "object-selector-type.h"
#include "operation-types.h"
#include "player-equip.h"
#include "unwind.h"

const int ARMOUR_EQUIP_DELAY = 5;

operation_types use_an_item_menu(ItemDef *&target, operation_types oper,
                int item_type=OSEL_ANY,
                const char* prompt=nullptr,
                function<bool ()> allowcancel = [](){ return true; });
// Change the lambda to always_true<> when g++ 4.7 support is dropped.

bool oni_drunken_swing();
bool drink(ItemDef* potion = nullptr);
bool invisibility_target_check(const char* prompt);

bool god_hates_brand(const int brand);

bool scroll_hostile_check(scroll_type which_scroll);
bool scroll_has_targeter(scroll_type which_scroll);
bool read(ItemDef* scroll = nullptr, dist *target=nullptr);

bool auto_wield();

bool use_an_item(operation_types oper, ItemDef *target=nullptr);
operation_types item_to_oper(const ItemDef *target);
int default_osel(operation_types oper);

bool item_is_worn(int inv_slot);

bool enchant_weapon(ItemDef &wpn, bool quiet);
bool enchant_armour(ItemDef &arm, bool quiet);

void prompt_inscribe_item();

bool has_drunken_brawl_targets();

string item_equip_verb(const ItemDef& item);
string item_unequip_verb(const ItemDef& item);

bool handle_chain_removal(vector<ItemDef*>& to_remove, bool interactive);
bool try_equip_item(ItemDef& item);
bool try_unequip_item(ItemDef& item);
bool can_unequip_item(ItemDef& item, bool silent = false);
bool warn_about_changing_gear(const vector<ItemDef*>& to_remove,
                              ItemDef* to_equip = nullptr);

void do_equipment_change(ItemDef* to_equip, EEquipmentSlot equip_slot,
                         vector<ItemDef*> to_remove);

string cannot_put_on_talisman_reason(const ItemDef& talisman, bool temp = true);
bool use_talisman(ItemDef& talisman);

bool uncancel_brand_weapon();
bool uncancel_enchant_weapon();
bool uncancel_identify();
bool uncancel_enchant_armour();
bool uncancel_amnesia();
bool uncancel_blinking();
