/**
 * @file
 * @brief Brand/ench/etc effects that might alter something in an
 *             unexpected way.
**/

#pragma once

#include <string>

#include "beh-type.h"
#include "daction-type.h"
#include "god-type.h"
#include "killer-type.h"
#include "monster-type.h"
#include "spell-type.h"

class Actor;
struct Bolt;
struct Vector2Int;
struct ItemDef;
struct mgen_data;
class MonEnchant;
class Monster;

enum explosion_fineff_type : int {
    EXPLOSION_FINEFF_GENERIC,
    EXPLOSION_FINEFF_INNER_FLAME,
    EXPLOSION_FINEFF_CONCUSSION,
    EXPLOSION_FINEFF_PYROMANIA,
};

void schedule_mirror_damage_fineff(const Actor* attack, const Actor* defend,
                                   int dam);
void schedule_anguish_fineff(const Actor* attack, int dam);
void schedule_ru_retribution_fineff(const Actor* attack, const Actor* defend,
                                    int dam);
void schedule_trample_follow_fineff(const Actor* attack, const Vector2Int& pos);
void schedule_blink_fineff(const Actor* blinker, const Actor* other = nullptr);
void schedule_teleport_fineff(const Actor* defend);
void schedule_trj_spawn_fineff(const Actor* attack, const Actor* defend,
                               const Vector2Int& pos, int dam);
void schedule_blood_fineff(const Actor* defend, const Vector2Int& pos,
                           int blood_amount);
void schedule_deferred_damage_fineff(const Actor* attack, const Actor* defend,
                                     int dam, bool attacker_effects,
                                     bool fatal = true);
void schedule_starcursed_merge_fineff(const Actor* merger);
void schedule_shock_discharge_fineff(const Actor* discharger, Actor& oppressor,
                                     Vector2Int pos, int pow,
                                     string shock_source);
void schedule_explosion_fineff(Bolt& beam, string boom, string sanct,
                               explosion_fineff_type typ,
                               const Actor* flame_agent,
                               string poof);
void schedule_splinterfrost_fragment_fineff(Bolt& beam, string msg);
void schedule_delayed_action_fineff(daction_type action,
                                    const string& final_msg);
void schedule_kirke_death_fineff(const string& final_msg);
void schedule_rakshasa_clone_fineff(const Actor* defend, const Vector2Int& pos);
void schedule_bennu_revive_fineff(const Monster* bennu);
void schedule_avoided_death_fineff(Monster* mons);
void schedule_infestation_death_fineff(Vector2Int pos, const string& name);
void schedule_make_derived_undead_fineff(Vector2Int pos, mgen_data mg, int xl,
                                         const string& agent,
                                         const string& msg,
                                         bool act_immediately = false);
void schedule_mummy_death_curse_fineff(const Actor* attack,
                                       const Monster* dead_mummy,
                                       EKillerType killer, int pow);
void schedule_summon_dismissal_fineff(const Actor* _defender);
void schedule_spectral_weapon_fineff(const Actor& attack, const Actor& defend,
                                     ItemDef* weapon);
void schedule_lugonu_meddle_fineff();
void schedule_jinxbite_fineff(const Actor* defend);
void schedule_beogh_resurrection_fineff(bool end_ostracism_only = false);
void schedule_dismiss_divine_allies_fineff(const EGodType god);
void schedule_death_spawn_fineff(EMonsterType mon_type, Vector2Int pos, int dur,
                                 int summon_type = SPELL_NO_SPELL);
void schedule_death_spawn_fineff(mgen_data mg);
void schedule_detonation_fineff(const Vector2Int& pos, const ItemDef* wpn);
void schedule_stardust_fineff(Actor* agent, int power, int max_stars,
                              bool is_star_jelly = false);
void schedule_pyromania_fineff();
void schedule_celebrant_bloodrite_fineff();


void fire_final_effects();
void clear_final_effects();
