/**
 * @file
 * @brief Misc functions.
**/

#pragma once

#include <set>

#include "ac-type.h"
#include "beam-type.h"
#include "branch-type.h"
#include "equipment-slot.h"
#include "item-prop-enum.h"
#include "potion-type.h"
#include "size-type.h"
#include "tag-version.h"

struct Bolt;

void init_properties();

#define ITEM_NAME_KEY "name"

typedef uint32_t armflags_t;
#define ard(flg, lev) (armflags_t)((flg) * ((lev) & 7))

enum armour_flag
{
    ARMF_NO_FLAGS           = 0,
    // multilevel resistances
    ARMF_RES_FIRE           = 1 << 0,
    ARMF_RES_COLD           = 1 << 3,
    ARMF_RES_NEG            = 1 << 6,
    // misc (multilevel)
    ARMF_STEALTH            = 1 << 9,
    ARMF_REGENERATION       = 1 << 13,

    ARMF_LAST_MULTI, // must be >= any multi, < any boolean, exact value doesn't matter

    // boolean resists
    ARMF_WILLPOWER          = 1 << 17,
    ARMF_RES_ELEC           = 1 << 18,
    ARMF_RES_POISON         = 1 << 19,
    ARMF_RES_CORR           = 1 << 20,
    ARMF_RES_STEAM          = 1 << 21,
    // vulnerabilities
    ARMF_VUL_FIRE           = ard(ARMF_RES_FIRE, -1),
    ARMF_VUL_COLD           = ard(ARMF_RES_COLD, -1),
};

enum item_rarity_type
{
    RARITY_NONE,
    RARITY_VERY_RARE,
    RARITY_RARE,
    RARITY_UNCOMMON,
    RARITY_COMMON,
    RARITY_VERY_COMMON,
};

#define AMU_REFLECT_SH 5*2

/// Removed items that have item knowledge.
extern const set<pair<EObjectClassType, int> > removed_items;
/// Check for membership in removed_items.
bool item_type_removed(EObjectClassType base, int subtype);

// cursed:
bool item_is_cursable(const ItemDef &item);
inline constexpr bool item_type_has_curses(EObjectClassType base_type)
{
        return base_type == OBJ_WEAPONS || base_type == OBJ_ARMOUR
               || base_type == OBJ_JEWELLERY || base_type == OBJ_STAVES;
}

// stationary:
bool item_is_stationary(const ItemDef &item) PURE;

// item descriptions:
void     set_equip_desc(ItemDef &item, iflags_t flags);
iflags_t get_equip_desc(const ItemDef &item) PURE;

bool  is_hard_helmet(const ItemDef &item) PURE;

// ego items:
brand_type choose_weapon_brand(weapon_type wpn_type);
special_armour_type choose_armour_ego(armour_type arm_type);
bool item_always_has_ego(const ItemDef &item) PURE;
bool set_item_ego_type(ItemDef &item, EObjectClassType item_type,
                       int ego_type);
brand_type get_weapon_brand(const ItemDef &item) PURE;
special_armour_type get_armour_ego_type(const ItemDef &item) PURE;
special_missile_type get_ammo_brand(const ItemDef &item) PURE;
brand_type get_special_brand_for(weapon_type wpn_type) PURE;

// staff functions:
const char* staff_type_name(stave_type staff) PURE;
ESkillType staff_skill(stave_type staff) PURE;
EBeamType staff_damage_type(stave_type staff) PURE;
int staff_damage_mult(stave_type staff) PURE;
AcType staff_ac_check(stave_type staff) PURE;

// armour functions:
bool armour_is_enchantable(const ItemDef &item) PURE;
int armour_max_enchant(const ItemDef &item) PURE;
bool armour_type_is_hide(armour_type type) PURE;
bool armour_is_hide(const ItemDef &item) PURE;
bool armour_is_special(const ItemDef &item) PURE;
bool armour_is_aux(armour_type arm) PURE;
int armour_acq_weight(const armour_type armour) PURE;

EEquipmentSlot get_armour_slot(const ItemDef &item) PURE;
EEquipmentSlot get_armour_slot(armour_type arm) IMMUTABLE;

bool jewellery_is_amulet(const ItemDef &item) PURE;
bool jewellery_is_amulet(int sub_type) IMMUTABLE;

armour_type hide_for_monster(EMonsterType mc) PURE;
EMonsterType monster_for_hide(armour_type arm) PURE;

int fit_armour_size(const ItemDef &item, size_type size) PURE;
bool check_armour_size(const ItemDef &item, size_type size) PURE;
bool check_armour_size(armour_type sub_type, size_type size) PURE;

int wand_charge_value(int type, int item_level = 1) PURE;
#if TAG_MAJOR_VERSION == 34
bool is_known_empty_wand(const ItemDef &item) PURE;
#endif
bool is_offensive_wand(const ItemDef &item) PURE;
bool is_enchantable_weapon(const ItemDef &weapon, bool unknown = false) PURE;
bool is_enchantable_armour(const ItemDef &arm, bool unknown = false) PURE;

bool is_shield(const ItemDef *item) PURE;
bool is_shield(const ItemDef &item) PURE;
bool is_offhand(const ItemDef &item) PURE;
bool is_shield_incompatible(const ItemDef &weapon,
                            const ItemDef *shield = nullptr) PURE;
bool shield_reflects(const ItemDef &shield) PURE;
int shield_block_limit(const ItemDef &shield) PURE;

bool is_regen_item(const ItemDef& item);
bool is_mana_regen_item(const ItemDef& item);

// Only works for armour/weapons/missiles
// weapon functions:
int weapon_rarity(int w_type) IMMUTABLE;

bool is_weapon_too_large(const ItemDef &item, size_type size) PURE;

hands_reqd_type basic_hands_reqd(const ItemDef &item, size_type size) PURE;
hands_reqd_type hands_reqd(const Actor* ac, EObjectClassType base_type, int sub_type);

bool is_giant_club_type(int wpn_type) IMMUTABLE;
bool is_ranged_weapon_type(int wpn_type) IMMUTABLE;
bool is_blessed_weapon_type(int wpn_type) IMMUTABLE;
bool is_demonic_weapon_type(int wpn_type) IMMUTABLE;

bool is_melee_weapon(const ItemDef &weapon) PURE;
bool is_demonic(const ItemDef &item) PURE;
bool is_blessed(const ItemDef &item) PURE;
bool is_blessed_convertible(const ItemDef &item) PURE;
bool convert2good(ItemDef &item);
bool convert2bad(ItemDef &item);

vorpal_damage_type get_vorpal_type(const ItemDef &item) PURE;
int get_damage_type(const ItemDef &item) PURE;
int single_damage_type(const ItemDef &item) PURE;

bool is_brandable_weapon(const ItemDef &wpn, bool allow_ranged, bool divine = false);

ESkillType item_attack_skill(const ItemDef &item) PURE;
ESkillType item_attack_skill(EObjectClassType wclass, int wtype) IMMUTABLE;

bool item_skills(const ItemDef &item, set<ESkillType> &skills);

// launcher and ammo functions:
bool is_range_weapon(const ItemDef &item) PURE;
bool is_crossbow(const ItemDef &item) PURE;
bool is_slowed_by_armour(const ItemDef *item) PURE;
const char *missile_name(missile_type ammo) IMMUTABLE;
string launched_projectile_name(const ItemDef &item);
bool is_throwable(const Actor *actor, const ItemDef &wpn) PURE;

bool ammo_always_destroyed(const ItemDef &missile) PURE;
bool ammo_never_destroyed(const ItemDef &missile) PURE;
int  ammo_destroy_chance(const ItemDef &missile) PURE;
int  ammo_type_damage(int missile_type) PURE;

int weapon_reach(const ItemDef &item) PURE;

// gem functions:
int gem_time_limit(gem_type gem) PURE;
const char *gem_adj(gem_type gem) IMMUTABLE;
branch_type branch_for_gem(gem_type gem) PURE;
gem_type gem_for_branch(branch_type br) PURE;

// Macguffins
bool item_is_unique_rune(const ItemDef &item) PURE;
bool item_is_orb(const ItemDef &orb) PURE;
bool item_is_collectible(const ItemDef &item) PURE;
bool item_is_horn_of_geryon(const ItemDef &item) PURE;
bool item_is_spellbook(const ItemDef &item) PURE;

bool is_xp_evoker(const ItemDef &item);
int &evoker_debt(int evoker_type);
int &evoker_plus(int evoker_type);
void expend_xp_evoker(int evoker_type);
int evoker_charge_xp_debt(int evoker_type);
int evoker_charges(int evoker_type);
int evoker_max_charges(int evoker_type);
void print_xp_evoker_recharge(const ItemDef &evoker, int gained, bool silenced);

// ring functions:
bool jewellery_type_has_pluses(int jewel_type) PURE;
bool jewellery_has_pluses(const ItemDef &item) PURE;
bool ring_has_stackable_effect(const ItemDef &item) PURE;

item_rarity_type consumable_rarity(const ItemDef &item);
item_rarity_type consumable_rarity(EObjectClassType base_type, int sub_type);

bool oni_likes_potion(potion_type type);

// generic item property functions:
int armour_type_prop(const uint8_t arm, const armour_flag prop) PURE;

int get_armour_res_fire(const ItemDef &arm, bool check_artp) PURE;
int get_armour_res_cold(const ItemDef &arm, bool check_artp) PURE;
int get_armour_res_poison(const ItemDef &arm, bool check_artp) PURE;
int get_armour_res_elec(const ItemDef &arm, bool check_artp) PURE;
int get_armour_life_protection(const ItemDef &arm, bool check_artp) PURE;
int get_armour_willpower(const ItemDef &arm, bool check_artp) PURE;
int get_armour_res_corr(const ItemDef &arm) PURE;
bool get_armour_see_invisible(const ItemDef &arm, bool check_artp) PURE;
bool get_armour_rampaging(const ItemDef &arm, bool check_artp) PURE;

int get_jewellery_res_fire(const ItemDef &ring, bool check_artp) PURE;
int get_jewellery_res_cold(const ItemDef &ring, bool check_artp) PURE;
int get_jewellery_res_poison(const ItemDef &ring, bool check_artp) PURE;
int get_jewellery_res_elec(const ItemDef &ring, bool check_artp) PURE;
int get_jewellery_life_protection(const ItemDef &ring, bool check_artp) PURE;
int get_jewellery_willpower(const ItemDef &ring, bool check_artp) PURE;
bool get_jewellery_see_invisible(const ItemDef &ring, bool check_artp) PURE;

int property(const ItemDef &item, int prop_type) PURE;
int armour_prop(int armour, int prop_type) PURE;
bool gives_ability(const ItemDef &item) PURE;
bool gives_resistance(const ItemDef &item) PURE;
bool item_is_jelly_edible(const ItemDef &item);
EEquipmentSlot get_item_slot(EObjectClassType type, int sub_type) IMMUTABLE;
EEquipmentSlot get_item_slot(const ItemDef &item) PURE;

vector<EEquipmentSlot> get_all_item_slots(const ItemDef& item) PURE;

int weapon_base_price(weapon_type type) PURE;
int missile_base_price(missile_type type) PURE;
int armour_base_price(armour_type type) PURE;

string item_base_name(const ItemDef &item);
string item_base_name(EObjectClassType type, int sub_type);
const char *weapon_base_name(weapon_type subtype) IMMUTABLE;
weapon_type name_nospace_to_weapon(string name_nospace);
string talisman_type_name(int sub_type);
const vector<talisman_type> talismans_by_tier(int tier);
int talisman_tier(talisman_type type);

void initialise_item_sets(bool reset = false);
void force_item_set_choice(item_set_type typ, int sub_type);
void populate_sets_by_obj_type();
void mark_inventory_sets_unknown();
void maybe_mark_set_known(EObjectClassType type, int sub_type);
int item_for_set(item_set_type typ);
bool item_excluded_from_set(EObjectClassType type, int sub_type);
bool item_known_excluded_from_set(EObjectClassType type, int sub_type);
item_set_type item_set_by_name(string name);
string item_name_for_set(item_set_type typ);

void seen_item(ItemDef &item);

static inline bool is_weapon(const ItemDef &item)
{
    return item.base_type == OBJ_WEAPONS || item.base_type == OBJ_STAVES;
}

inline constexpr bool item_type_is_equipment(EObjectClassType base_type)
{
        return base_type == OBJ_WEAPONS || base_type == OBJ_ARMOUR
               || base_type == OBJ_JEWELLERY || base_type == OBJ_STAVES
               || base_type == OBJ_GIZMOS;
}

bool item_gives_equip_slots(const ItemDef& item);

bool item_grants_flight(const ItemDef& item);

bool is_equippable_item(const ItemDef& item);
bool is_usable_talisman(const ItemDef& item);

void remove_whitespace(string &str);

int jewellery_usefulness_limit(jewellery_type type);
