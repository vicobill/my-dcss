/**
 * @file
 * @brief Miscellaneous debugging functions.
**/

#pragma once

#include <vector>

using std::vector;

EMonsterType debug_prompt_for_monster();
ESkillType debug_prompt_for_skill(const char *prompt);
ESkillType skill_from_name(const char *name);

int debug_cap_stat(int stat);

void debug_dump_levgen();
void debug_show_builder_logs();

struct item_def;
string debug_art_val_str(const item_def& item);

class Monster;
struct coord_def;

string debug_coord_str(const coord_def &pos);

string debug_constriction_string(const Actor *act);
void debug_dump_constriction(const Actor *act);
void debug_dump_mon(const Monster* mon, bool recurse);
void debug_dump_item(const char *name, int num, const item_def &item,
                       PRINTF(3, ));


string debug_mon_str(const Monster* mon);

void wizard_toggle_dprf();
void debug_list_vacant_keys();

vector<string> level_vault_names(bool force_all=false);
