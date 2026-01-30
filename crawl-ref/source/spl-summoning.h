#pragma once

#include "beam.h"
#include "beh-type.h"
#include "enum.h"
#include "god-type.h"
#include "item-prop-enum.h"
#include "spl-cast.h"

// How many aut until the next monster is spawned by Oblivion Howl?
#define NEXT_OBLIVION_SPAWN_KEY "next_doom_hound"

#define DRAGON_CALL_POWER_KEY "dragon_call_power"

#define SIMULACRUM_TYPE_KEY "simulacrum_type"

#define HOARFROST_SHOTS_KEY "hoarfrost_shot_count"
constexpr int MAX_HOARFROST_SHOTS = 4;

#define HELLFIRE_PATH_KEY "hellfire_mortar_path"

#define SERVITOR_SPELL_KEY "servitor_spell"

#define CLOCKWORK_BEE_TARGET "clockwork_bee_target"

#define PARAGON_WEAPON_KEY "paragon_weapon"
#define PARAGON_MID_KEY "paragon_mid"

#define SPLINTERFROST_POWER_KEY "splinterfrost_power"

#define PHALANX_BARRIER_POWER_KEY "phalanx_barrier_power"

#define RENDING_BLADE_MP_KEY "rending_blade_mp"
#define RENDING_BLADE_POWER_KEY "rending_blade_power"

constexpr int BOULDER_ABRASION_DAMAGE = 5;
constexpr int PARAGON_FINISHER_MID_CHARGE = 8;
constexpr int PARAGON_FINISHER_MAX_CHARGE = 14;

bool player_summon_check(const vector<EMonsterType>& types, int max_range = 2,
                         int exclude_range = 0, Vector2Int pos = Vector2Int());
bool player_summon_check(EMonsterType type, int max_range = 2,
                         int exclude_range = 0, Vector2Int pos = Vector2Int());

ESpret cast_summon_small_mammal(int pow, bool fail);

bool canine_familiar_is_alive();
Monster *find_canine_familiar();
ESpret cast_call_canine_familiar(int pow, bool fail);

ESpret cast_awaken_armour(int pow, bool fail);
ESpret cast_summon_ice_beast(int pow, bool fail);
ESpret cast_summon_cactus(int pow, bool fail);
ESpret cast_monstrous_menagerie(Monster* caster, int pow);
ESpret cast_sphinx_sisters(const Actor& caster, int pow, bool fail);
ESpret cast_summon_dragon(Actor *caster, int pow, bool fail = false);
ESpret cast_summon_hydra(Actor *caster, int pow, bool fail = false);
ESpret cast_summon_mana_viper(int pow, bool fail);
bool summon_berserker(int pow, Actor *caster,
                      EMonsterType override_mons = MONS_PROGRAM_BUG);
ESpret cast_summon_berserker(int pow, bool fail);
bool summon_holy_warrior(int pow, bool punish);
ESpret cast_summon_holy_warrior(int pow, bool fail);

bool tukima_affects(const Actor &target);
void cast_tukimas_dance(int pow, Actor *target);
ESpret cast_conjure_ball_lightning(int pow, bool fail);
int ball_lightning_hd(int pow, bool random = true);
int mons_ball_lightning_hd(int pow, bool random = true);
int mons_ball_lightning_per_cast(int pow, bool random = true);
DiceDef lightning_spire_damage(int pow);
ESpret cast_forge_lightning_spire(int pow, bool fail);

ESpret cast_call_imp(int pow, bool fail);
ESpret summon_shadow_creatures();
ESpret cast_summon_horrible_things(int pow, bool fail);
bool can_cast_malign_gateway();
void create_malign_gateway(Vector2Int point, beh_type beh, string cause,
                           int pow, bool is_player = false);
ESpret cast_malign_gateway(Actor* caster, int pow, bool fail = false,
                          bool test = false);
Vector2Int find_gateway_location(Actor* caster);
bool is_gateway_target(const Actor& caster, Vector2Int location);
ESpret cast_summon_forest(Actor* caster, int pow, bool fail, bool test=false);
ESpret cast_forge_blazeheart_golem(int pow, bool fail);

ESpret cast_dragon_call(int pow, bool fail);
void do_dragon_call(int time);

void oblivion_howl(int time);

ESpellType player_servitor_spell();
bool spell_servitorable(ESpellType spell);
void init_servitor(Monster* servitor, Actor* caster, int pow);
ESpret cast_spellspark_servitor(int pow, bool fail);
void remove_player_servitor();

EMonsterType pick_random_wraith();
ESpret cast_haunt(int pow, const Vector2Int& where, bool fail);

ESpret cast_martyrs_knell(const Actor* caster, int pow, bool fail);

Monster* find_battlesphere(const Actor* agent);
ESpret cast_battlesphere(Actor* agent, int pow, bool fail);
void end_battlesphere(Monster* mons, bool killed);
bool battlesphere_can_mirror(ESpellType spell);
vector<ESpellType> player_battlesphere_spells();
bool trigger_battlesphere(Actor* agent);
DiceDef battlesphere_damage_from_power(int pow);
DiceDef battlesphere_damage_from_hd(int hd);

ESpret cast_fulminating_prism(Actor* caster, int pow,
                                  const Vector2Int& where, bool fail,
                                  bool is_shadow = false);
int prism_hd(int pow, bool random = true);

Monster* find_spectral_weapon(const ItemDef& weapon);
void end_spectral_weapon(Monster* mons, bool killed, bool quiet = false);
void check_spectral_weapon(Actor &agent);
Monster* create_spectral_weapon(const Actor &agent, Vector2Int pos,
                                ItemDef& weapon);

ESpret cast_infestation(int pow, Bolt &beam, bool fail);

void summoned_monster(const Monster* mons, const Actor* caster,
                      ESpellType spell);
bool summons_are_capped(ESpellType spell);
int summons_limit(ESpellType spell, bool player);
int count_summons(const Actor *summoner, ESpellType spell);

vector<Vector2Int> find_briar_spaces(bool just_check = false);
void fedhas_wall_of_briars();
ESpret fedhas_grow_ballistomycete(const Vector2Int& target, bool fail);
ESpret fedhas_overgrow(bool fail);
ESpret fedhas_grow_oklob(const Vector2Int& target, bool fail);

ESpret kiku_unearth_wretches(bool fail);

ESpret cast_foxfire(Actor &agent, int pow, bool fail,
                   bool marshlight = false);
ESpret foxfire_swarm();
bool summon_hell_out_of_bat(const Actor &agent, Vector2Int pos);
bool summon_spider(const Actor &agent, Vector2Int pos, ESpellType spell, int pow);
ESpret summon_spiders(Monster &agent, int pow);
bool summon_swarm_clone(const Monster& agent, Vector2Int target_pos);

ESpret summon_butterflies();

int barrelling_boulder_hp(int pow);
ESpret cast_broms_barrelling_boulder(Actor& agent, Vector2Int pos, int pow, bool fail);

string mons_simulacrum_immune_reason(const Monster *mons);
ESpret cast_simulacrum(Vector2Int target, int pow, bool fail);

DiceDef hoarfrost_cannonade_damage(int pow, bool finale);
ESpret cast_hoarfrost_cannonade(const Actor& agent, int pow, bool fail);

DiceDef hellfire_mortar_damage(int pow);
ESpret cast_hellfire_mortar(const Actor& agent, Bolt& beam, int pow, bool fail);

bool make_soul_wisp(const Actor& agent, Actor& victim);

ESpret cast_clockwork_bee(Vector2Int target, bool fail);
void handle_clockwork_bee_spell(int turn);
void clockwork_bee_go_dormant(Monster& bee);
bool clockwork_bee_recharge(Actor& agent, Monster& bee);
void clockwork_bee_pick_new_target(Monster& bee);
void launch_clockwork_bee(const Actor& agent);

DiceDef diamond_sawblade_damage(int power);
vector<Vector2Int> diamond_sawblade_spots(bool actual);
ESpret cast_diamond_sawblades(int power, bool fail);

string surprising_crocodile_unusable_reason(const Actor& agent,
                                            const Vector2Int& target, bool actual);
bool surprising_crocodile_can_drag(const Actor& agent, const Vector2Int& target,
                                   bool actual);
ESpret cast_surprising_crocodile(Actor& agent, const Vector2Int& targ,
                                int pow, bool fail);

ESpret cast_platinum_paragon(const Vector2Int& target, int pow, bool fail);
void paragon_attack_trigger();
Monster* find_player_paragon();
int paragon_charge_level(const Monster& paragon);
void paragon_charge_up(Monster& paragon);
bool paragon_defense_bonus_active();

ESpret cast_walking_alembic(const Actor& agent, int pow, bool fail);
void alembic_brew_potion(Monster& mons);

ESpret cast_monarch_bomb(const Actor& agent, int pow, bool fail);
bool monarch_deploy_bomblet(Monster& original, const Vector2Int& target,
                            bool quiet = false);
vector<Vector2Int> get_monarch_detonation_spots(const Actor& agent);
ESpret monarch_detonation(const Actor& agent, int pow, bool fail);

ESpret cast_splinterfrost_shell(const Actor& agent, const Vector2Int& aim, int pow,
                             bool fail);
vector<Vector2Int> get_wall_ring_spots(const Vector2Int& center,
                                      const Vector2Int& aim,
                                      int num_walls, bool water_okay = false);
bool splinterfrost_block_fragment(Monster& block, const Vector2Int& aim);

ESpret cast_summon_seismosaurus_egg(const Actor& agent, int pow, bool fail);

ESpret cast_phalanx_beetle(const Actor& agent, int pow, bool fail);

DiceDef rending_blade_damage(int power, bool include_mp);
ESpret cast_rending_blade(int pow, bool fail);
void trigger_rending_blade();
