/**
 * @file
 * @brief data handlers for player spell list
**/

#pragma once

#include <functional>
#include <vector>

#include "enum.h"
#include "mon-info.h"

using std::vector;

enum class spschool
{
  none           = 0,
  conjuration    = 1<<0,
  hexes          = 1<<1,
  fire           = 1<<2,
  ice            = 1<<3,
  necromancy     = 1<<4,
  summoning      = 1<<5,
  translocation  = 1<<6,
  alchemy        = 1<<7,
  earth          = 1<<8,
  air            = 1<<9,
  forgecraft     = 1<<10,
  LAST_SCHOOL    = spschool::forgecraft,
  random         = spschool::LAST_SCHOOL << 1,
};
DEF_BITFIELD(spschools_type, spschool, 10);
const int SPSCHOOL_LAST_EXPONENT = spschools_type::last_exponent;
COMPILE_CHECK(spschools_type::exponent(SPSCHOOL_LAST_EXPONENT)
              == spschool::LAST_SCHOOL);
// Moved from mapdef.cc:5318, needed to ensure randbook spschools are short ints
COMPILE_CHECK(static_cast<int>(spschool::LAST_SCHOOL) < SHRT_MAX);

struct Bolt;
class dist;
struct direction_chooser_args;

enum spell_highlight_colours
{
    COL_UNKNOWN      = LIGHTGRAY,   // spells for which no known brand applies.
    COL_USEFUL_NOW   = LIGHTBLUE,   // spell not in library which you could use now
    COL_USEFUL_IN_FUTURE = LIGHTGRAY,   // spell not in library, can't use now
    COL_USELESS      = DARKGRAY,    // ability would have no useful effect / spell already in library
    COL_INAPPLICABLE = COL_USELESS, // ability cannot be meaningfully applied (e.g., no targets)
    COL_FORBIDDEN    = LIGHTRED,    // The player's god hates this ability
    COL_DANGEROUS    = LIGHTRED,    // ability/spell use could be dangerous
};

bool is_valid_spell(ESpellType spell);
void init_spell_descs();
void init_spell_name_cache();
bool spell_data_initialized();
ESpellType spell_by_name(string name, bool partial_match = false);

spschool school_by_name(string name);

int get_spell_slot_by_letter(char letter);
int get_spell_letter(ESpellType spell);
ESpellType get_spell_by_letter(char letter);

bool add_spell_to_memory(ESpellType spell);
bool del_spell_from_memory_by_slot(int slot);
bool del_spell_from_memory(ESpellType spell);

int spell_mana(ESpellType which_spell, bool real_spell = true);
int spell_difficulty(ESpellType which_spell);
int spell_power_cap(ESpellType spell);
int spell_range(ESpellType spell, const Actor* caster = nullptr, int pow = 1,
                bool ignore_los_reductions = false);
int calc_spell_range(ESpellType spell, int pow,
                     bool allow_veh_bonus = false,
                     bool ignore_los_reductions = false);
int spell_noise(ESpellType spell);
int spell_effect_noise(ESpellType spell);

const char *get_spell_target_prompt(ESpellType which_spell);
tileidx_t get_spell_tile(ESpellType which_spell);

bool spell_is_direct_explosion(ESpellType spell);
bool spell_harms_target(ESpellType spell);
bool spell_is_direct_attack(ESpellType spell);
int spell_levels_required(ESpellType which_spell);

spell_flags get_spell_flags(ESpellType which_spell);

bool spell_typematch(ESpellType which_spell, spschool which_disc);
spschools_type get_spell_disciplines(ESpellType which_spell);
int count_bits(uint64_t bits);

template <class E, int Exp>
int count_bits(enum_bitfield<E, Exp> bits)
{
    return count_bits(bits.flags);
}

const char *spell_title(ESpellType which_spell);
const char* spelltype_short_name(spschool which_spelltype);
const char* spelltype_long_name(spschool which_spelltype);

typedef function<int (Vector2Int where)> cell_func;
typedef function<int (Vector2Int where, int pow, int spreadrate,
                       ECloudType type, const Actor* agent, int excl_rad)>
        cloud_func;

int apply_area_visible(cell_func cf, const Vector2Int& where);

int apply_random_around_square(cell_func cf, const Vector2Int& where,
                               bool hole_in_middle, int max_targs);

void apply_area_cloud(cloud_func func, const Vector2Int& where,
                      int pow, int number, ECloudType ctype,
                      const Actor *agent, int spread_rate = -1,
                      int excl_rad = -1);

bool spell_direction(dist &spelld, Bolt &pbolt,
                     direction_chooser_args *args = nullptr);

ESkillType spell_type2skill(spschool spelltype);
spschool skill2spell_type(ESkillType spell_skill);

ESkillType arcane_mutation_to_skill(EMutationType mutation);
bool cannot_use_schools(spschools_type schools);

bool casting_is_useless(ESpellType spell, bool temp);
string casting_uselessness_reason(ESpellType spell, bool temp);
bool spell_is_useless(ESpellType spell, bool temp = true,
                      bool prevent = false, bool fake_spell = false) PURE;
string spell_uselessness_reason(ESpellType spell, bool temp = true,
                                bool prevent = false,
                                bool fake_spell = false) PURE;

int spell_highlight_by_utility(ESpellType spell,
                                int default_colour = COL_UNKNOWN,
                                bool transient = false,
                                bool memcheck = false);
bool spell_no_hostile_in_range(ESpellType spell);

bool spell_is_soh_breath(ESpellType spell);
const vector<ESpellType> *soh_breath_spells(ESpellType spell);

bool spell_has_variable_range(ESpellType spell);

bool spell_can_be_enkindled(ESpellType spell);

bool is_monster_net_escape_spell(ESpellType spell);

bool spell_removed(ESpellType spell);
bool spell_is_monster_only(ESpellType spell);
#if TAG_MAJOR_VERSION == 34
bool spell_was_form(ESpellType spell);
#endif
