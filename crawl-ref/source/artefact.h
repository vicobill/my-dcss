/**
 * @file
 * @brief Random and unrandom artefact functions.
**/

#pragma once
#include <cstdint>
#include <string>

#include "artefact-prop-type.h"
#include "defines.h"
#include "item-prop-enum.h"
#include "unique-item-status-type.h"
#include "object-class-type.h"
#include "killer-type.h"
#include "fixedvector.h"


#define ART_PROPERTIES ARTP_NUM_PROPERTIES

#define ARTEFACT_PROPS_KEY  "artefact_props"
#define ARTEFACT_NAME_KEY   "artefact_name"
#define ARTEFACT_APPEAR_KEY "artefact_appearance"
#define FIXED_PROPS_KEY     "artefact_fixed_props"

#define EMBRACE_ARMOUR_KEY "embrace_armour"
#define VICTORY_STAT_KEY    "victory_stat"
#define VICTORY_CONDUCT_KEY "victory_conduct"

struct Bolt;
struct ItemDef;
class Actor;
class CrawlVector;
class Monster;

enum unrand_flag_type
{
    UNRAND_FLAG_NONE             = 0x00,
    UNRAND_FLAG_SPECIAL          = 0x01,
    UNRAND_FLAG_HOLY             = 0x02,
                              // = 0x04,  // was UNRAND_FLAG_UNHOLY
    UNRAND_FLAG_EVIL             = 0x08,
    UNRAND_FLAG_UNCLEAN          = 0x10,
    UNRAND_FLAG_CHAOTIC          = 0x20,
                              // = 0x40,  // was UNRAND_FLAG_CORPSE_VIOLATING
    UNRAND_FLAG_NOGEN            = 0x80,
                              // =0x100,  // was UNRAND_FLAG_RANDAPP
    UNRAND_FLAG_UNIDED           =0x200,
    UNRAND_FLAG_SKIP_EGO         =0x400,
    UNRAND_FLAG_DELETED          =0x800,
    // Please make sure it fits in unrandart_entry.flags (currently 16 bits).
};

struct unrandart_entry
{
    const char *name;        // true name of unrandart
    const char *unid_name;   // un-id'd name of unrandart
    const char *type_name;   // custom item type
    const char *inscrip;     // extra inscription
    const char *dbrand;      // description of extra brand
    const char *descrip;     // description of extra power

    int pref_max_level;

    EObjectClassType base_type;
    uint8_t           sub_type;
    EObjectClassType fallback_base_type;
    uint8_t           fallback_sub_type;
    int               fallback_brand;
    short             plus;
    short             plus2;
    colour_t          colour;

    short         value;
    uint16_t      flags;

    short prpty[ART_PROPERTIES];

    void (*equip_func)(ItemDef* item, bool* show_msgs, bool unmeld);
    void (*unequip_func)(ItemDef* item, bool* show_msgs);
    void (*world_reacts_func)(ItemDef* item);
    void (*melee_effects)(ItemDef* item, Actor* attacker,
                          Actor* defender, bool mondied, int damage);
    void (*launch)(Bolt* beam);
    void (*death_effects)(ItemDef* item, Monster* mons, killer_type killer);
};

bool is_artefact(const ItemDef &item);
bool is_random_artefact(const ItemDef &item);
bool is_unrandom_artefact(const ItemDef &item, int which = 0);
bool is_special_unrandom_artefact(const ItemDef &item);

void artefact_fixup_props(ItemDef &item);

unique_item_status_type get_unique_item_status(int unrand_index);
void set_unique_item_status(const ItemDef& item,
                            unique_item_status_type status);

string get_artefact_base_name(const ItemDef &item, bool terse = false);
string get_artefact_name(const ItemDef &item, bool force_known = false);

void set_artefact_name(ItemDef &item, const string &name);

string make_artefact_name(const ItemDef &item, bool appearance = false);
string replace_name_parts(const string &name_in, const ItemDef& item);

int find_okay_unrandart(uint8_t aclass, uint8_t atype, int item_level,
                        bool in_abyss);

typedef FixedVector< int, ART_PROPERTIES >  artefact_properties_t;

void artefact_desc_properties(const ItemDef         &item,
                              artefact_properties_t  &proprt);

void artefact_properties(const ItemDef &item,
                              artefact_properties_t  &proprt);
void populate_armour_intrinsic_artps(const armour_type arm,
                                     artefact_properties_t &proprt);

int artefact_property(const ItemDef &item, artefact_prop_type prop);

bool make_item_randart(ItemDef &item, bool ignore_mundane = false);
void make_ashenzari_randart(ItemDef &item);
bool make_item_unrandart(ItemDef &item, int unrand_index);
void setup_unrandart(ItemDef &item, bool creating = true);

void fill_gizmo_properties(CrawlVector& gizmos);

bool randart_is_bad(const ItemDef &item);
bool randart_is_bad(const ItemDef &item, artefact_properties_t &proprt);

int find_unrandart_index(const ItemDef& artefact);

const unrandart_entry* get_unrand_entry(int unrand_index);

void artefact_set_property(ItemDef           &item,
                           artefact_prop_type  prop,
                           int                 val);

/// Type for the value of an artefact property
enum artefact_value_type
{
    ARTP_VAL_BOOL,  ///< bool (e.g. Fly)
    ARTP_VAL_POS,   ///< Positive integer (e.g. x% chance to get angry)
    ARTP_VAL_BRAND, ///< Brand (e.g. flaming, heavy).
                    ///      See \ref brand_type in item-prop-enum.h
    ARTP_VAL_ANY,   ///< int (e.g. dex-4, AC+4, SH+8)
};
artefact_value_type artp_value_type(artefact_prop_type prop);
bool artp_value_is_valid(artefact_prop_type prop, int value);

const char *artp_name(artefact_prop_type prop);
artefact_prop_type artp_type_from_name(const string &name);
bool artp_potentially_good(artefact_prop_type prop);
bool artp_potentially_bad(artefact_prop_type prop);
artefact_prop_type ego_to_artprop(special_armour_type type);

int get_unrandart_num(const char *name);
int extant_unrandart_by_exact_name(string name);

void unrand_reacts();
void unrand_death_effects(Monster* mons, killer_type killer);

bool item_type_can_be_artefact(EObjectClassType typ);

bool are_fixed_props_ok(ItemDef& item);
