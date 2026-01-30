/**
 * @file
 * @brief Functions used during combat.
**/

#pragma once

#include <list>
#include <functional>

#include "mon-enum.h"
#include "target.h"
#include "wu-jian-attack-type.h"

enum stab_type
{
    STAB_NO_STAB,                    //    0
    STAB_DISTRACTED,
    STAB_CONFUSED,
    STAB_FLEEING,
    STAB_INVISIBLE,
    STAB_HELD_IN_NET,
    STAB_PETRIFYING,
    STAB_PETRIFIED,
    STAB_PARALYSED,
    STAB_SLEEPING,
    STAB_ALLY,
    STAB_BLIND,
    NUM_STABS
};

bool fight_melee(Actor *attacker, Actor *defender, bool is_rampage = false,
                 bool *did_hit = nullptr, bool simu = false);

void player_attempted_attack(bool trigger_effects, bool maintain_statuses = true,
                             Actor* primary_target = nullptr);

EBeamType get_beam_resist_type(EBeamType flavour);
int resist_adjust_damage(const Actor *defender, EBeamType flavour,
                         int rawdamage);

int apply_chunked_AC(int dam, int ac);

int melee_confuse_chance(int HD);

bool wielded_weapon_check(string attack_verb="");

stab_type find_player_stab_type(const Monster &victim);

int stab_bonus_denom(stab_type stab);

bool should_cleave_into(const Actor &attacker, const Actor &defender);
bool _monster_has_reachcleave(const Actor &attacker);
bool force_player_cleave(Vector2Int target);
bool attack_cleaves(const Actor &attacker, const ItemDef *weapon = nullptr);
bool weapon_cleaves(const ItemDef &item);
int weapon_hits_per_swing(const ItemDef &item);
bool weapon_multihits(const ItemDef *item);
void get_cleave_targets(const Actor &attacker, const Vector2Int& def,
                        list<Actor*> &targets, int which_attack = -1,
                        bool force_cleaving = false,
                        const ItemDef *weapon = nullptr,
                        int reach_bonus = 0);

class attack;
int to_hit_pct(const MonsterInfo& mi, attack &atk,
               bool melee, bool penetrating, int distance);
int to_hit_pct_aux(const MonsterInfo& mi, attack &atk);
int mon_to_hit_base(int hd, bool skilled);
int mon_to_hit_pct(int to_land, int scaled_ev);
int mon_shield_bypass(int hd);
int mon_beat_sh_pct(int bypass, int scaled_sh);

int weapon_min_delay_skill(const ItemDef &weapon);
int weapon_min_delay(const ItemDef &weapon, bool check_speed = true);
int weapon_adjust_delay(const ItemDef &weapon, int base_delay, bool random = true);

int mons_weapon_damage_rating(const ItemDef &launcher);

bool player_unrand_bad_attempt(const ItemDef &weapon,
                               const Actor *defender,
                               bool check_only);
bool player_unrand_bad_attempt(const ItemDef *weapon,
                               const ItemDef *offhand,
                               const Actor *defender,
                               bool check_only);

bool player_unrand_bad_target(const ItemDef &weapon,
                              const Actor &defender,
                              bool check_only);
bool player_unrand_bad_target(const ItemDef *weapon,
                              const ItemDef *offhand,
                              const Actor &defender,
                              bool check_only);

bool bad_attack(const Monster *mon, string& adj, string& suffix,
                bool& would_cause_penance,
                Vector2Int attack_pos = Vector2Int(0, 0));

bool stop_attack_prompt(const Monster* mon, bool beam_attack,
                        Vector2Int beam_target, bool *prompted = nullptr,
                        Vector2Int attack_pos = Vector2Int(0, 0),
                        bool check_only = false);

bool stop_attack_prompt(Targeter &hitfunc, const char* verb,
                        function<bool(const Actor *victim)> affects = nullptr,
                        bool *prompted = nullptr,
                        const Monster *mons = nullptr,
                        bool check_only = false);

string stop_summoning_reason(resists_t resists, EMonClassFlags flags);
bool stop_summoning_prompt(resists_t resists = MR_NO_FLAGS,
                           EMonClassFlags flags = M_NO_FLAGS,
                           string verb = "do that");

bool warn_about_bad_targets(ESpellType spell, vector<Vector2Int> targets,
                            function<bool(const Monster& mon)> should_ignore = nullptr,
                            const char* msg = "Cast it anyway?");
bool warn_about_bad_targets(const char* source_name, vector<Vector2Int> targets,
                            function<bool(const Monster&)> should_ignore = nullptr,
                            const char* msg = "Cast it anyway?");

bool can_reach_attack_between(Vector2Int source, Vector2Int target, int range);
DiceDef spines_damage(EMonsterType mon);
int archer_bonus_damage(int hd);

int aux_to_hit();

bool weapon_uses_strength(ESkillType wpn_skill);
int stat_modify_damage(int base_dam, ESkillType wpn_skill);
int apply_weapon_skill(int base_dam, ESkillType wpn_skill, bool random);
int apply_fighting_skill(int base_dam, bool aux, bool random);
int throwing_base_damage_bonus(const ItemDef &projectile, bool random);
int brand_adjust_weapon_damage(int base_dam, int brand, bool random);
int resonance_damage_mod(int dam, bool random);

int unarmed_base_damage(bool random);
int unarmed_base_damage_bonus(bool random);
