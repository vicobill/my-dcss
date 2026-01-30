/**
 * @file
 * @brief Dungeon branch classes
**/

#pragma once

#include <vector>

#include "enum.h"
#include "branch-type.h"
#include "item-prop-enum.h"
#include "player.h"

#define BRANCH_NOISE_AMOUNT 6

using std::vector;

typedef set<string> string_set;

enum class brflag
{
    none                = 0,

    no_map              = (1 << 0), // Can't be magic mapped or remembered.
    islanded            = (1 << 1), // May have isolated zones with no stairs.
    no_x_level_travel   = (1 << 2), // Can't cross-level travel to or from it.
    no_items            = (1 << 3), // Branch gets no random items.
    dangerous_end       = (1 << 4), // bottom level is more dangerous than normal
    spotty              = (1 << 5), // Connect vaults with more open paths, not hallways.
    no_shafts           = (1 << 6), // Don't generate random shafts.
    fully_map           = (1 << 7), // Fully map floors on entry, no explore
                                    // traps, piety or healing.
};
DEF_BITFIELD(branch_flags_t, brflag);

enum class branch_noise
{
    normal,
    quiet,
    loud,
};

static const int DEFAULT_MON_DIE_SIZE = 12;
static const int HELL_MON_DIE_SIZE = 6;

struct Branch
{
    EBranchType id;
    EBranchType parent_branch;

    int mindepth;               // min/max possible parent depth for this branch
    int maxdepth;

    int numlevels;              // depth of the branch
    int absdepth;               // base item generation/etc depth

    branch_flags_t branch_flags;

    EDungeonFeatureType entry_stairs;
    EDungeonFeatureType exit_stairs;
    EDungeonFeatureType escape_feature; // for branches with no up hatches allowed
    const char* shortname;      // "Slime Pits"
    const char* longname;       // "The Pits of Slime"
    const char* abbrevname;     // "Slime"
    const char* entry_message;
    colour_t floor_colour;          // Zot needs special handling.
    colour_t rock_colour;
    int travel_shortcut;         // Which key to press for travel.
    vector<rune_type> runes;      // Contained rune(s) (if any).
    branch_noise ambient_noise; // affects noise loudness
    int mon_die_size;           // size of the dice to roll to determine mons/floor

    vector<EBranchType> descent_parents; // descent parent branches
    string_set uniq_map_tags;   // buniq_* maps used in this branch
};

enum class branch_iterator_type
{
    logical,
    danger,
};

class branch_iterator
{
public:
    branch_iterator(branch_iterator_type type = branch_iterator_type::logical);

    operator bool() const;
    const Branch* operator*() const;
    const Branch* operator->() const;
    branch_iterator& operator++();
    branch_iterator operator++(int);

private:
    const EBranchType* branch_order() const;

private:
    branch_iterator_type iter_type;
    int i;
};

extern const Branch branches[NUM_BRANCHES];
extern FixedVector<LevelId, NUM_BRANCHES> brentry;
extern FixedVector<int, NUM_BRANCHES> brdepth;
extern FixedVector<int, NUM_BRANCHES> branch_bribe;
extern EBranchType root_branch;

const Branch& your_branch();

bool at_branch_bottom();
bool is_hell_subbranch(EBranchType branch);
bool is_hell_branch(EBranchType branch);
bool is_random_subbranch(EBranchType branch);
bool is_connected_branch(const Branch *branch);
bool is_connected_branch(EBranchType branch);
bool is_connected_branch(LevelId place);
bool branch_has_rune(EBranchType branch);
LevelId current_level_parent();

EBranchType branch_by_abbrevname(const string &branch, EBranchType err = NUM_BRANCHES);
EBranchType branch_by_shortname(const string &branch);

int ambient_noise(EBranchType branch = you.where_are_you);

EBranchType get_branch_at(const Vector2Int& pos);
bool branch_is_unfinished(EBranchType branch);

EBranchType parent_branch(EBranchType branch);
vector<EBranchType> descent_parents(EBranchType branch);

string branch_noise_desc(EBranchType br);
string branch_rune_desc(EBranchType br, bool remaining_only);
EBranchType rune_location(rune_type rune);

vector<EBranchType> random_choose_disabled_branches();

bool vaults_is_locked();
void lock_vaults();
void unlock_vaults();
