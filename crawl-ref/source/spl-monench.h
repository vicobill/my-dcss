#pragma once

#include "constrict-type.h"
#include "random.h"
#include "spl-cast.h"

struct Bolt;
class Actor;
class Monster;

#define VILE_CLUTCH_POWER_KEY "vile_clutch_power"
#define FASTROOT_POWER_KEY "fastroot_power"
#define RIMEBLIGHT_POWER_KEY "rimeblight_power"
#define RIMEBLIGHT_TICKS_KEY "rimeblight_ticks"
#define RIMEBLIGHT_DEATH_KEY "death_by_rimeblight"

int englaciate(Vector2Int where, int pow, Actor *agent);
ESpret cast_englaciation(int pow, bool fail);
bool corona_monster(Monster* mons, const Actor* source);

//returns true if it slowed the monster
bool do_slow_monster(Monster& mon, const Actor *agent, int dur = 0);
bool silence_monster(Monster& mon, const Actor* agent, int dur);
bool enfeeble_monster(Monster &mon, int pow);
bool enfeeble_player(Actor* source, int pow);
ESpret cast_vile_clutch(int pow, Bolt &beam, bool fail);
bool start_ranged_constriction(Actor& caster, Actor& target, int duration,
                               constrict_type type);

DiceDef rimeblight_dot_damage(int pow, bool random = true);
string describe_rimeblight_damage(int pow, bool terse);
void do_rimeblight_explosion(Vector2Int pos, int power, int size);
bool maybe_spread_rimeblight(Monster& victim, int power);
bool apply_rimeblight(Monster& victim, int power, bool quiet = false);
void tick_rimeblight(Monster& victim);

ESpret cast_sign_of_ruin(Actor& caster, Vector2Int target, int duration, bool check_only = false);

ESpret cast_percussive_tempering(const Actor& caster, Monster& target, int power, bool fail);
bool is_valid_tempering_target(const Monster& mon, const Actor& caster,
                               bool ignore_temp = false);

void do_vexed_attack(Actor& actor, bool always_hit_ally = false);

int gloom_success_chance(int power, int target_hd);
ESpret cast_gloom(const Actor *caster, int pow, bool fail, bool tracer = false);
