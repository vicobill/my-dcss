/**
 * @file
 * @brief Functions for handling player mutations.
**/

#pragma once

#include <string>
#include <vector>

#include "bane-type.h"
#include "mutation-type.h"
#include "transformation.h"
#include "externs.h"

using std::vector;

class formatted_string;

#define EVOLUTION_MUTS_KEY "evolution_muts"

#define RENOUNCE_POTIONS_TIMER_KEY "renounce_potions_timer"
#define RENOUNCE_SCROLLS_TIMER_KEY "renounce_scrolls_timer"
#define TELEPORTITIS_COOLDOWN_KEY "teleportitis_cooldown"
/** @brief 表示突变的持久性类别 */
enum mutation_permanence_class
{
    // Temporary mutations wear off after awhile
    MUTCLASS_TEMPORARY,
    // Normal mutations, permanent unless cured
    MUTCLASS_NORMAL,
    // Innate, permanent traits, like draconian breath
    MUTCLASS_INNATE
};

vector<EMutationType> get_removed_mutations();

void init_mut_index();

bool is_bad_mutation(EMutationType mut);
bool is_good_mutation(EMutationType mut);
bool is_body_facet(EMutationType mut);
bool is_slime_mutation(EMutationType mut);
bool is_makhleb_mark(EMutationType mut);

bool mutate(EMutationType which_mutation, const string &reason,
            bool failMsg = true,
            bool force_mutation = false, bool god_gift = false,
            bool beneficial = false,
            mutation_permanence_class mutclass = MUTCLASS_NORMAL);

bool _delete_single_mutation_level(EMutationType mutat,
                                   const string &reason, bool transient);

int mut_check_conflict(EMutationType mut, bool innate_only = false);
bool mut_is_compatible(EMutationType mut, bool base_only = false);

void display_mutations();
string describe_mutations(bool center_title);
string terse_mutation_list();
string get_mutation_desc(EMutationType mut);
string get_mutation_tags(EMutationType mut);

int get_mutation_cap(EMutationType mut);
void validate_mutations(bool debug_msg=false);

bool delete_mutation(EMutationType which_mutation, const string &reason,
                     bool failMsg = true,
                     bool force_mutation = false, bool god_gift = false);

bool delete_all_mutations(const string &reason);

const char* mutation_name(EMutationType mut, bool allow_category = false);
const char* category_mutation_name(EMutationType mut);
EMutationType mutation_from_name(string name, bool allow_category, vector<EMutationType> *partial_matches = nullptr);
EMutationType concretize_mut(EMutationType mut, mutation_permanence_class mutclass = MUTCLASS_NORMAL);

string mut_upgrade_summary(EMutationType mut);
int mutation_max_levels(EMutationType mut);
string mutation_desc(EMutationType which_mutat, int level = -1,
                          bool colour = false, bool is_sacrifice = false);

void roll_demonspawn_mutations();

bool perma_mutate(EMutationType which_mut, int how_much, const string &reason);
bool temp_mutate(EMutationType which_mut, const string &reason);
bool temp_mutation_wanes();
int temp_mutation_count();

void check_demonic_guardian();
void check_monster_detect();
int augmentation_amount();
void reset_powered_by_death_duration();
int protean_grace_amount();

bool delete_all_temp_mutations(const string &reason);
bool delete_temp_mutation();

tileidx_t get_mutation_tile(EMutationType mut);

void set_evolution_mut_xp(bool malignant);

const string bane_desc(bane_type bane);
const string bane_name(bane_type mut, bool dbkey = false);
int bane_base_duration(bane_type bane);
bane_type bane_from_name(string name, vector<bane_type> *partial_matches = nullptr);
bool add_bane(bane_type bane = NUM_BANES, string reason = "Doom",
              int duration = 0, int mult = 100);
void remove_bane(bane_type bane);
int xl_to_remove_bane(bane_type bane, int mult = 100);

bool skill_has_dilettante_penalty(ESkillType skill);

void maybe_apply_bane_to_monster(Monster& mons);
