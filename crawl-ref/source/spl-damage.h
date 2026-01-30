#pragma once

#include <vector>

#include "enum.h"
#include "mpr.h"
#include "spl-cast.h"

using std::vector;

struct Bolt;
struct dice_def;
class dist;

const int DEFAULT_SHATTER_DICE = 3;
const int FLAT_DISCHARGE_ARC_DAMAGE = 3;
const int AIRSTRIKE_PER_SPACE_BONUS = 2;
const int MAX_AIRSTRIKE_BONUS = 8 * AIRSTRIKE_PER_SPACE_BONUS;
const int GRAVE_CLAW_MAX_CHARGES = 3;

#define COUPLING_TIME_KEY "maxwells_charge_time"
#define FLAME_WAVE_POWER_KEY "flame_wave_power"
#define FROZEN_RAMPARTS_POWER_KEY "frozen_ramparts_power"
#define TOXIC_RADIANCE_POWER_KEY "toxic_radiance_power"
#define VORTEX_POWER_KEY "vortex_power"
#define FUSILLADE_POWER_KEY "fusillade_power"
#define GRAVE_CLAW_CHARGES_KEY "grave_claw_charges"
#define FORTRESS_BLAST_POS_KEY "fortress_blast_pos"


void setup_fire_storm(const Actor *source, int pow, Bolt &beam);
ESpret cast_fire_storm(int pow, Bolt &beam, bool fail);
bool cast_smitey_damnation(int pow, Bolt &beam);
ESpret cast_chain_spell(ESpellType spell_cast, int pow,
                            const Actor *caster, bool fail = false);
ESpret cast_chain_lightning(int pow, const Actor &caster, bool fail);
vector<coord_def> chain_lightning_targets();

ESpret trace_los_attack_spell(ESpellType spell, int pow,
                                  const Actor* agent);
ESpret fire_los_attack_spell(ESpellType spell, int pow, const Actor* agent,
                            bool fail = false, int* damage_done = nullptr);
int adjacent_huddlers(coord_def pos, bool only_in_sight = false);
void sonic_damage(bool scream);
bool mons_shatter(Monster* caster, bool actual = true);
void shillelagh(Actor *wielder, coord_def where, int pow);
ESpret cast_freeze(int pow, Monster* mons, bool fail);
ESpret cast_airstrike(int pow, coord_def target, bool fail);
int airstrike_space_around(coord_def target, bool count_invis);
dice_def base_airstrike_damage(int pow, bool random = false);
string describe_player_airstrike_dam(dice_def dice);
string airstrike_intensity_display(int empty_space, tileidx_t& tile);
string describe_resonance_strike_dam(dice_def dice);
ESpret cast_momentum_strike(int pow, coord_def target, bool fail);
ESpret cast_shatter(int pow, bool fail);
dice_def shatter_damage(int pow, Monster *mons = nullptr, bool random = false);
int terrain_shatter_chance(coord_def where, const Actor &agent);
ESpret cast_irradiate(int powc, Actor &caster, bool fail);
dice_def irradiate_damage(int powc, bool random = true);
bool ignite_poison_affects_cell(const coord_def where, Actor* agent);
int ignite_poison_net_work(Actor* agent);
ESpret cast_ignite_poison(Actor *agent, int pow, bool fail,
                              bool tracer = false);
ESpret cast_unravelling(coord_def target, int pow, bool fail);
string mons_inner_flame_immune_reason(const Monster *mons);
ESpret cast_inner_flame(coord_def target, int pow, bool fail);
int get_mercury_weaken_chance(int victim_hd);
dice_def poisonous_vapours_damage(int pow, bool random);
ESpret cast_poisonous_vapours(const Actor& agent, int pow, const coord_def target, bool fail);
bool safe_discharge(coord_def where, bool check_only = false,
                    bool exclude_center = true, bool arc_blade = false);
void discharge_at_location(int pow, const Actor &agent, coord_def location);
ESpret cast_discharge(int pow, const Actor &agent, bool fail = false,
                          bool prompt = true);
int discharge_max_damage(int pow);
ESpret cast_arcjolt(int pow, const Actor &agent, bool fail);
dice_def arcjolt_damage(int pow, bool random);
vector<coord_def> arcjolt_targets(const Actor &agent, bool actual);
vector<coord_def> galvanic_targets(const Actor &agent, coord_def pos, bool actual);
void do_galvanic_jolt(const Actor& agent, coord_def pos, dice_def damage);
void do_eel_melee_jolt(coord_def pos);
void do_eel_arcjolt();
bool mons_should_fire_plasma(int pow, const Actor &agent);
ESpret cast_plasma_beam(int pow, const Actor &agent, bool fail);
vector<coord_def> plasma_beam_targets(const Actor &agent, int pow, bool actual);
vector<coord_def> plasma_beam_paths(coord_def source, const vector<coord_def> &targets);
dice_def base_fragmentation_damage(int pow, bool random);
bool monster_type_is_fraggable(EMonsterType mc);
bool setup_fragmentation_beam(Bolt &beam, int pow, const Actor *caster,
                              const coord_def target, bool quiet,
                              const char **what, bool &hole);
ESpret cast_fragmentation(int powc, const Actor *caster,
                              const coord_def target, bool fail);
ESpret cast_polar_vortex(int powc, bool fail, bool no_prompt = false);
void polar_vortex_damage(Actor *caster, int dur);
dice_def polar_vortex_dice(int pow, bool random);
void cancel_polar_vortex();
coord_def get_thunderbolt_last_aim(Actor *caster);
dice_def thunderbolt_damage(int power, int arc);
ESpret cast_thunderbolt(Actor *caster, int pow, coord_def aim,
                            bool fail);
bool mons_should_fire_permafrost(int pow, const Actor &agent);
ESpret cast_permafrost_eruption(Actor &caster, int pow, bool fail);
set<coord_def> permafrost_targets(const Actor &caster, bool actual = true);

Actor* forest_near_enemy(const Actor *mon);
void forest_message(const coord_def pos, const string &msg,
                    msg_channel_type ch = MSGCH_PLAIN);
void forest_damage(const Actor *mon);

ESpret cast_toxic_radiance(Actor *caster, int pow, bool fail = false,
                               bool tracer = false);
void toxic_radiance_effect(Actor* agent, int mult, bool on_cast = false);

dice_def glaciate_damage(int pow, int eff_range);
ESpret cast_glaciate(Actor *caster, int pow, coord_def aim);

ESpret cast_scorch(const Actor& agent, int pow, bool fail = false);
dice_def scorch_damage(int pow, bool random);

vector<coord_def> get_ignition_blast_sources(const Actor *agent,
                                             bool tracer = false);
ESpret cast_ignition(const Actor *caster, int pow, bool fail);

ESpret cast_starburst(int pow, bool fail, bool tracer=false);

void seeker_attack(Monster& seeker, Actor& target);

ESpret cast_hailstorm(int pow, bool fail, bool tracer=false);

ESpret cast_flame_wave(int pow, bool fail);
void handle_flame_wave(int lvl);

ESpret cast_imb(int pow, bool fail);

dice_def toxic_bog_damage();
void actor_apply_toxic_bog(Actor *act);

vector<coord_def> find_ramparts_walls();
ESpret cast_frozen_ramparts(int pow, bool fail);
void end_frozen_ramparts();
dice_def ramparts_damage(int pow, bool random = true);

ESpret cast_searing_ray(Actor& agent, int pow, Bolt &beam, bool fail);
bool handle_searing_ray(Actor& agent, int turn);

vector<Monster *> find_maxwells_possibles();
ESpret cast_maxwells_coupling(int pow, bool fail, bool tracer = false);
void handle_maxwells_coupling();
void end_maxwells_coupling(bool quiet = false);

ESpret cast_noxious_bog(int pow, bool fail);
vector<coord_def> find_bog_locations(const coord_def &center);

vector<coord_def> find_near_hostiles(int range, bool affect_invis,
                                     const Actor& agent);

int siphon_essence_range();
bool siphon_essence_affects(const Monster &m);

dice_def jinxbite_damage(int pow, bool random);
void attempt_jinxbite_hit(Actor& victim);
dice_def boulder_damage(int pow, bool random);
void do_boulder_impact(Monster& boulder, Actor& victim, bool quiet = false);

dice_def electrolunge_damage(int pow);

int get_warp_space_chance(int pow);

dice_def default_collision_damage(int pow, bool random);
string describe_collision_dam(dice_def dice);

vector<coord_def> get_magnavolt_targets();
vector<coord_def> get_magnavolt_beam_paths(vector<coord_def>& targets);
ESpret cast_magnavolt(coord_def target, int pow, bool fail);

ESpret cast_fulsome_fusillade(int pow, bool fail);
void fire_fusillade();

ESpret cast_grave_claw(Actor& caster, coord_def targ, int pow, bool fail);
void gain_grave_claw_soul(bool silent = false, bool wizard = false);

ESpret cast_fortress_blast(Actor& caster, int pow, bool fail);
void unleash_fortress_blast(Actor& caster);
dice_def fortress_blast_damage(int AC, bool is_monster);

dice_def detonation_catalyst_damage(int pow, bool real, const item_def* wpn = nullptr);
void do_catalyst_explosion(coord_def center, const item_def* wpn);

ESpret cast_watery_grave();

ESpret cast_golden_breath(Bolt& beam, int power, bool fail);
