#pragma once

#include "externs.h"
#include "spl-cast.h"

class Actor;
class dist;
struct DiceDef;

const int GOLUBRIA_FUZZ_RANGE = 2;
const int GAVOTTE_DISTANCE = 4;

ESpret cast_disjunction(int pow, bool fail);
void disjunction_spell();

ESpret cast_blink(int pow, bool fail = false);
void uncontrolled_blink(bool override_stasis = false, int max_dist = LOS_RADIUS);
ESpret controlled_blink(bool safe_cancel = true, dist *target = nullptr);
void wizard_blink();
ESpret spider_jump();

int frog_hop_range();
ESpret frog_hop(bool fail, dist *target = nullptr);

string electric_charge_impossible_reason(bool allow_safe_monsters);
ESpret electric_charge(Actor& agent, int powc, bool fail, const Vector2Int &target);
bool find_charge_target(vector<Vector2Int> &target_path, int max_range,
                                Targeter *hitfunc, dist &target);
string movement_impossible_reason();

Vector2Int get_electric_charge_landing_spot(const Actor& agent,
                                           Vector2Int target,
                                           string* fail_reason = nullptr);

bool valid_electric_charge_target(const Actor& agent, Vector2Int target,
                                  string* fail_reason = nullptr);

bool hostile_teleport_is_possible();
bool hostile_teleport_player(Monster* mon_source = nullptr);
void you_teleport(bool is_hostile = false, mid_t teleportitis_source = MID_NOBODY);
void you_teleport_now(bool wizard_tele = false, string reason = "");
bool you_teleport_to(const Vector2Int where,
                     bool move_monsters = false);
bool cell_vetoes_teleport(Vector2Int cell, bool check_monsters = true,
                          bool wizard_tele = false);

ESpret cast_dimensional_bullseye(int pow, Monster *target, bool fail);

ESpret cast_manifold_assault(Actor& agent, int pow, bool fail, bool real = true,
                            Actor* katana_defender = nullptr);

struct Bolt;
ESpret cast_apportation(int pow, Bolt& beam, bool fail);
bool golubria_valid_cell(Vector2Int p, bool just_check = false);
ESpret cast_golubrias_passage(int pow, const Vector2Int& where, bool fail);

ESpret cast_dispersal(int pow, bool fail);

int gravitas_radius(int pow);
ESpret cast_gravitas(int pow, const Vector2Int& where, bool fail);
void pull_monsters_inward(const Vector2Int& center, int radius);

bool can_beckon(const Actor& beckoned);
bool can_beckon(const MonsterInfo& beckoned);
bool beckon(Actor &beckoned, const Bolt &path);
void attract_monsters(int delay);
void attract_monster(Monster &m, int max_move);
vector<Monster *> find_chaos_targets(bool just_check = false);
ESpret word_of_chaos(int pow, bool fail);
ESpret blinkbolt(int power, Bolt &beam, bool fail);

DiceDef piledriver_collision_damage(int pow, int dist, bool random);
bool piledriver_target_exists();
int piledriver_path_distance(const Vector2Int& target, bool actual);
ESpret cast_piledriver(const Vector2Int& target, int pow, bool fail);

DiceDef gavotte_impact_damage(int pow, int dist, bool random);
ESpret cast_gavotte(int pow, const Vector2Int dir, bool fail);
vector<Monster*> gavotte_affected_monsters(const Vector2Int dir);

ESpret cast_teleport_other(const Vector2Int& target, int power, bool fail);

vector<Vector2Int> get_bestial_landing_spots(Vector2Int target);
ESpret do_bestial_takedown(Vector2Int target);
