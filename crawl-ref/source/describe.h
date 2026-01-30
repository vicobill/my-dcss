/**
 * @file
 * @brief Functions used to print information about various game objects.
**/

#pragma once

#include <functional>
#include <sstream>
#include <string>

#include "attack.h"
#include "command-type.h"
#include "deck-type.h"
#include "enum.h"
#include "mon-util.h"
#include "tag-version.h"
#include "trap-type.h"

struct MonsterInfo;

// If you add any more description types, remember to also
// change item_description in externs.h
enum item_description_type
{
    IDESC_WANDS = 0,
    IDESC_POTIONS,
    IDESC_SCROLLS,                      // special field (like the others)
    IDESC_RINGS,
#if TAG_MAJOR_VERSION == 34
    IDESC_SCROLLS_II,
#endif
    IDESC_STAVES,
    NUM_IDESC
};

enum item_description_mode
{
    IDM_DEFAULT,
    IDM_PLAIN,
    IDM_DUMP,
    IDM_MONSTER,
    NUM_IDM_TYPES,
};

struct describe_info
{
    ostringstream body;
    string title;
    string prefix;
    string suffix;
    string footer;
    string quote;
};

bool is_dumpable_artefact(const ItemDef &item);

string get_item_description(const ItemDef &item,
                            item_description_mode mode = IDM_DEFAULT);

bool describe_feature_wide(const Vector2Int& pos, bool do_actions=false);
void describe_feature_type(EDungeonFeatureType feat);
string get_cloud_desc(ECloudType cloud, bool include_title = true);
void get_feature_desc(const Vector2Int &gc, describe_info &inf, bool include_extra = true);

command_type describe_item_popup(const ItemDef &item,
                                 function<void (string&)> fixup_desc = nullptr,
                                 bool do_actions = false);
bool describe_item(ItemDef &item, function<void (string&)> fixup_desc = nullptr,
    bool do_actions = true);
string describe_item_rarity(const ItemDef &item);
void get_item_desc(const ItemDef &item, describe_info &inf);
void inscribe_item(ItemDef &item);
void target_item(ItemDef &item);
void desc_randart_props(const ItemDef &item, vector<string> &lines);
string damage_rating(const ItemDef *item, int *rating_value = nullptr);

int describe_monster(const MonsterInfo &mi, const string& footer = "");

void get_monster_db_desc(const MonsterInfo &mi, describe_info &inf,
                         bool &has_stat_desc, bool mark_spells=false);
EBranchType serpent_of_hell_branch(EMonsterType m);
string serpent_of_hell_flavour(EMonsterType m);

string player_spell_desc(ESpellType spell);
void get_spell_desc(const ESpellType spell, describe_info &inf);
void describe_spell(ESpellType spelled,
                    const MonsterInfo *mon_owner = nullptr,
                    const ItemDef* item = nullptr);

void describe_ability(EAbilityType ability);
void describe_deck(deck_type deck);
void describe_mutation(EMutationType mut);
void describe_bane(bane_type bane);
string bane_long_description(bane_type bane, bool ignore_player = false);

string short_ghost_description(const Monster *mon, bool abbrev = false);
string get_ghost_description(const MonsterInfo &mi, bool concise = false);

string get_skill_description(ESkillType skill, bool need_title = false);

void describe_skill(ESkillType skill);

int hex_chance(const ESpellType spell, const MonsterInfo* mon_owner,
               bool is_wand = false);
void describe_to_hit(const MonsterInfo& mi, ostringstream &result,
                     const ItemDef* weapon = nullptr, bool verbose = false,
                     attack *source = nullptr, int distance = 0);

void describe_hit_chance(int hit_chance, ostringstream &result,
                         const ItemDef *weapon,
                         bool verbose = false, int distance_from = 0);

string get_command_description(const command_type cmd, bool terse);

int show_description(const string &body, const tile_def *tile = nullptr);
int show_description(const describe_info &inf, const tile_def *tile = nullptr);
string process_description(const describe_info &inf, bool include_title = true);

const char* get_size_adj(const size_type size, bool ignore_medium = false);

const char* jewellery_base_ability_string(int subtype);
string artefact_inscription(const ItemDef& item);
void add_inscription(ItemDef &item, string inscrip);

string trap_name(trap_type trap);
string full_trap_name(trap_type trap);
int str_to_trap(const string &s);

string extra_cloud_info(ECloudType ECloudType);

string desc_resist(int level, int max = 1,
                   bool immune = false, bool allow_spacing = true);

string player_species_name();

/* Public for testing purposes only: do not use elsewhere. */
string _monster_habitat_description(const MonsterInfo& mi);
