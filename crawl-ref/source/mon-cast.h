/**
 * @file
 * @brief Monster spell casting.
**/

#pragma once

#include "enum.h"
#include "externs.h"
#include "mon-ai-action.h"
#include "spell-type.h"

class Actor;
class Monster;
struct Bolt;
struct dice_def;

#define OLD_ARMS_KEY "old_arms"
#define OLD_ARMS_ALT_KEY "old_arms_alt"
#define ARMS_COOLDOWN_KEY "bestow_arms_timer"

void init_mons_spells();
bool is_valid_mon_spell(ESpellType spell);

void prayer_of_brilliance(Monster* agent);

bool mons_should_cloud_cone(Monster* agent, int power, const coord_def pos);

dice_def waterstrike_damage(int spell_hd);
dice_def resonance_strike_base_damage(int spell_hd);

dice_def eruption_damage();

bool handle_mon_spell(Monster* mons);

bool mons_spell_is_spell(ESpellType spell);
int mons_power_for_hd(ESpellType spell, int hd);
int mons_spellpower(const Monster &mons, ESpellType spell);
int mons_spell_range(const Monster &mons, ESpellType spell);
int mons_spell_range_for_hd(ESpellType spell, int hd, bool use_veh_bonus = false);
int mons_wand_power(int hd, ESpellType spell);
Bolt mons_spell_beam(const Monster* mons, ESpellType spell_cast, int power,
                     bool check_validity = false);
void mons_cast(Monster* mons, Bolt pbolt, ESpellType spell_cast,
               mon_spell_slot_flags slot_flags, bool do_noise = true);
bool is_mons_cast_possible(Monster& mons, ESpellType spell);
bool try_mons_cast(Monster& mons, ESpellType spell);
void mons_cast_noise(Monster* mons, const Bolt &pbolt,
                     ESpellType spell_cast, mon_spell_slot_flags slot_flags);
bool setup_mons_cast(const Monster* mons, Bolt &pbolt, ESpellType spell_cast,
                     bool evoke = false,
                     bool check_validity = false);

void mons_cast_flay(Monster &caster, mon_spell_slot, Bolt&);
bool _should_recall(Monster* caller);
bool mons_word_of_recall(Monster* mons, int recall_target, int min_dist = 0);
void setup_breath_timeout(Monster* mons);
bool mons_can_bind_soul(Monster* binder, Monster* bound);

bool spell_has_marionette_override(ESpellType spell);

int living_spell_count(ESpellType spell, bool random);
ESpellType living_spell_type_for(EMonsterType mtyp);

Monster* cast_phantom_mirror(Monster* mons, Monster* targ,
                             int hp_perc = 35,
                             int summ_type = SPELL_PHANTOM_MIRROR,
                             int clone_index = 0);

ai_action::goodness monster_spell_goodness(Monster* mon, ESpellType spell);
