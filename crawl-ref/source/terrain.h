/**
 * @file
 * @brief Terrain related functions.
**/

#pragma once

#include <memory>
#include <vector>

#include "command-type.h"
#include "enum.h"
#include "god-type.h"
#include "terrain-change-type.h"

using std::vector;

class  Actor;
struct Vector2Int;

typedef FixedArray<bool, GXM, GYM> map_mask_boolean;

// Precomputes slime wall neighbours for all squares on the map. Handy if
// you need to make a lot of slime wall checks (such as for travel).
class unwind_slime_wall_precomputer
{
public:
    unwind_slime_wall_precomputer(bool docompute = true);
    ~unwind_slime_wall_precomputer();
private:
    bool did_compute_mask;
};

Actor* actor_at(const Vector2Int& c);

bool cell_is_solid(const Vector2Int &c);
bool cell_is_invalid_target(const Vector2Int &c);
bool cell_is_runed(const Vector2Int &p);

bool feat_is_malign_gateway_suitable(EDungeonFeatureType feat);
bool feat_is_wall(EDungeonFeatureType feat);
bool feat_is_opaque(EDungeonFeatureType feat);
bool feat_is_solid(EDungeonFeatureType feat);
bool feat_has_solid_floor(EDungeonFeatureType feat);
bool feat_has_dry_floor(EDungeonFeatureType feat);
bool feat_is_door(EDungeonFeatureType feat);
bool feat_is_closed_door(EDungeonFeatureType feat);
bool feat_is_open_door(EDungeonFeatureType feat);
bool feat_is_sealed(EDungeonFeatureType feat);
bool feat_is_runed(EDungeonFeatureType feat);
bool feat_is_statuelike(EDungeonFeatureType feat);
bool feat_is_permarock(EDungeonFeatureType feat);
bool feat_is_endless(EDungeonFeatureType feat);
bool feat_can_wall_jump_against(EDungeonFeatureType feat);
bool feat_is_diggable(EDungeonFeatureType feat);

bool feat_is_stone_stair_down(EDungeonFeatureType feat);
bool feat_is_stone_stair_up(EDungeonFeatureType feat);
bool feat_is_stone_stair(EDungeonFeatureType feat);
bool feat_is_staircase(EDungeonFeatureType feat);
bool feat_is_escape_hatch(EDungeonFeatureType feat);
bool feat_is_trap(EDungeonFeatureType feat);
command_type feat_stair_direction(EDungeonFeatureType feat);
bool feat_is_portal(EDungeonFeatureType feat);
bool feat_is_tree(EDungeonFeatureType feat);
bool feat_is_flammable(EDungeonFeatureType feat);
bool feat_is_metal(EDungeonFeatureType feat);

bool feat_is_stair(EDungeonFeatureType feat);
bool feat_is_travelable_stair(EDungeonFeatureType feat);
bool feat_is_gate(EDungeonFeatureType feat);

string feat_preposition(EDungeonFeatureType feat, bool active = false,
                        const Actor* who = nullptr);
string stair_climb_verb(EDungeonFeatureType feat);

bool feat_is_deep_water(EDungeonFeatureType feat);
bool feat_is_shallow_water(EDungeonFeatureType feat);
bool feat_is_water(EDungeonFeatureType feat);
bool feat_is_lava(EDungeonFeatureType feat);
EGodType feat_altar_god(EDungeonFeatureType feat);
EDungeonFeatureType altar_for_god(EGodType god);

bool feat_is_altar(EDungeonFeatureType feat);
bool feat_is_player_altar(EDungeonFeatureType grid);
bool feat_is_hell_subbranch_exit(EDungeonFeatureType feat);

bool feat_is_branch_entrance(EDungeonFeatureType feat);
bool feat_is_branch_exit(EDungeonFeatureType feat);
bool feat_is_portal_entrance(EDungeonFeatureType feat);
bool feat_is_portal_exit(EDungeonFeatureType feat);

bool feat_is_bidirectional_portal(EDungeonFeatureType feat);
bool feat_is_descent_exitable(EDungeonFeatureType feat);
bool feat_is_fountain(EDungeonFeatureType feat);
bool feat_is_food(EDungeonFeatureType feat);
bool feat_is_reachable_past(EDungeonFeatureType feat);

bool feat_is_critical(EDungeonFeatureType feat);
bool feat_is_valid_border(EDungeonFeatureType feat);
bool feat_is_mimicable(EDungeonFeatureType feat, bool strict = true);
bool feat_is_shaftable(EDungeonFeatureType feat);
bool feat_suppress_blood(EDungeonFeatureType feat);

int count_neighbours_with_func(const Vector2Int& c, bool (*checker)(EDungeonFeatureType));

void find_connected_identical(const Vector2Int& d, set<Vector2Int>& out, bool known_only = false);

bool slime_wall_neighbour(const Vector2Int& c);
int count_adjacent_slime_walls(const Vector2Int &pos);
int slime_wall_corrosion(Actor* act);
void slime_wall_damage(Actor* act, int delay);

int count_adjacent_icy_walls(const Vector2Int &pos);

bool near_visible_wall(Vector2Int observer_pos, Vector2Int cell);

void get_door_description(int door_size, const char** adjective,
                          const char** noun);
void feat_splash_noise(EDungeonFeatureType feat);
bool feat_destroys_items(EDungeonFeatureType feat);
bool feat_eliminates_items(EDungeonFeatureType feat);

// Terrain changed under 'pos', perform necessary effects.
void dungeon_terrain_changed(const Vector2Int &pos,
                             EDungeonFeatureType feat = DNGN_UNSEEN,
                             bool preserve_features = false,
                             bool preserve_items = false,
                             bool wizmode = false);
void dungeon_change_base_terrain(Vector2Int pos, EDungeonFeatureType nfeat);

// Moves everything on the level at src to dst.
void dgn_move_entities_at(Vector2Int src,
                          Vector2Int dst,
                          bool move_player,
                          bool move_monster,
                          bool move_items);

bool swap_features(const Vector2Int &pos1, const Vector2Int &pos2,
                   bool swap_everything = false, bool announce = true);

bool slide_feature_over(const Vector2Int &src,
                        Vector2Int preferred_dest = Vector2Int(-1, -1),
                        bool announce = false);

void fall_into_a_pool(EDungeonFeatureType terrain);

void                 init_feat_desc_cache();
EDungeonFeatureType feat_by_desc(string desc);
const char* feat_type_name(EDungeonFeatureType feat);

EDungeonFeatureType dungeon_feature_by_name(const string &name);
vector<string> dungeon_feature_matches(const string &name);
const char *dungeon_feature_name(EDungeonFeatureType rfeat);
void destroy_wall(const Vector2Int& p);
void set_terrain_changed(const Vector2Int c);
bool cell_triggers_conduct(const Vector2Int pos);
bool is_boring_terrain(EDungeonFeatureType feat);

void dgn_check_terrain_items(const Vector2Int &pos, bool preserve_items,
                             bool keep_in_sight = false);

EDungeonFeatureType orig_terrain(Vector2Int pos);
EDungeonFeatureType orig_terrain_no_mimic(Vector2Int pos);
void temp_change_terrain(Vector2Int pos, EDungeonFeatureType newfeat, int dur,
                         terrain_change_type type = TERRAIN_CHANGE_GENERIC,
                         int mid = MID_NOBODY);
bool revert_terrain_change(Vector2Int pos,
                           terrain_change_type ctype = NUM_TERRAIN_CHANGE_TYPES);
bool is_temp_terrain(Vector2Int pos);

bool plant_forbidden_at(const Vector2Int &p, bool connectivity_only = false);

vector<Vector2Int> get_push_spaces(const Vector2Int& pos, bool push_actor,
                    const vector<Vector2Int>* excluded);
bool has_push_spaces(const Vector2Int& pos, bool push_actor,
                    const vector<Vector2Int>* excluded);
bool push_items_from(const Vector2Int& pos, const vector<Vector2Int>* excluded);
Vector2Int push_actor_from(const Vector2Int& pos, const vector<Vector2Int>* excluded, bool random);
Vector2Int push_or_teleport_actor_from(const Vector2Int& pos);

void dgn_close_door(const Vector2Int &dest);
void dgn_open_door(const Vector2Int &dest);
void dgn_break_door(const Vector2Int &dest);

void ice_wall_damage(Monster &victim, int delay);
void frigid_walls_damage(int delay);

void descent_crumble_stairs();
void descent_reveal_stairs();

EDungeonFeatureType feat_at_no_mimic(Vector2Int pos);
