/**
 * @file
 * @brief Functions used when placing monsters in the dungeon.
**/

#pragma once

#include <vector>

#include "conduct-type.h"
#include "coord-def.h"
#include "dungeon-char-type.h"
#include "dungeon-feature-type.h"
#include "level-id.h"
#include "mgen-enum.h"
#include "mon-enum.h"
#include "monster-type.h"
#include "tag-version.h"
#include "trap-type.h"

using std::vector;

class Actor;
class Monster;
class mons_spec;
struct mgen_data;

/* ***********************************************************************
 * Creates a monster near the place specified in the mgen_data, producing
 * a "puff of smoke" message if the monster cannot be placed. This is usually
 * used for summons and other monsters that want to appear near a given
 * position like a summon.
 * Returns null on failure, the monster otherwise.
 * *********************************************************************** */
Monster* create_monster(mgen_data mg, bool fail_msg = true);

/* ***********************************************************************
 * Primary function to create monsters. See mgen_data for details on monster
 * placement.
 * *********************************************************************** */
Monster* mons_place(mgen_data mg);

bool needs_resolution(EMonsterType mon_type);

EMonsterType resolve_monster_type(EMonsterType mon_type,
                                  EMonsterType &base_type,
                                  proximity_type proximity = PROX_ANYWHERE,
                                  Vector2Int *pos = nullptr,
                                  unsigned mmask = 0,
                                  LevelId *place = nullptr,
                                  bool *want_band = nullptr,
                                  bool allow_ood = true);

EMonsterType fixup_zombie_type(const EMonsterType cls,
                               const EMonsterType base_type);

/* ***********************************************************************
 * This isn't really meant to be a public function. It is a low level
 * monster placement function used by dungeon building routines and
 * mons_place(). If you need to put a monster somewhere, use mons_place().
 * Summoned creatures can be created with create_monster().
 * *********************************************************************** */
Monster* place_monster(mgen_data mg, bool force_pos = false, bool dont_place = false);

/* ***********************************************************************
 * Returns a monster class type of a zombie for generation
 * on the player's current level.
 * cs:         Restrict to monster types that fit this zombie type
 *             (e.g. monsters with skeletons for MONS_DRAUGR)
 * pos:        Check habitat at position.
 * for_wretch: Whether this monster is intended only for use by Kiku's
 *             Unearth Wretches (which has some unique restrictions).
 * *********************************************************************** */
EMonsterType pick_local_zombifiable_monster(LevelId place,
                                            EMonsterType cs = MONS_NO_MONSTER,
                                            const Vector2Int& pos = Vector2Int(),
                                            bool for_wretch = false);

EMonsterType pick_local_wretch(LevelId place);

void roll_zombie_hp(Monster* mon);

void define_zombie(Monster* mon, EMonsterType ztype, EMonsterType cs);

class LevelId;

EMonsterType pick_random_monster(LevelId place,
                                 EMonsterType kind = RANDOM_MONSTER,
                                 LevelId *final_place = nullptr,
                                 bool allow_ood = true);

conduct_type god_hates_monster(EMonsterType type);
conduct_type god_hates_monster(const Monster &mon);
bool mons_can_hate(EMonsterType type);
void check_lovelessness(Monster &mon);

bool find_habitable_spot_near(const Vector2Int& where, EMonsterType mon_type,
                              int radius, Vector2Int& result, int exclude_radius = -1,
                              const Actor* in_sight_of = nullptr,
                              bool no_sanctuary = true);
bool you_can_see_habitable_spot_near(Vector2Int pos, EHabitatType habitat,
                                     int max_radius, int exclude_radius = 0);
bool you_can_see_habitable_spot_near(EHabitatType habitat, int max_radius,
                                     int exclude_radius = 0);

EMonsterType random_demon_by_tier(int tier);
EMonsterType summon_any_demon(EMonsterType dct, bool use_local_demons = false);

EHabitatType habitat_for_any(const vector<EMonsterType>& mon_types);

bool habitat_is_compatible(EHabitatType ht, EDungeonFeatureType feat);
bool monster_habitable_feat(const Monster* mon,
                            EDungeonFeatureType feat);
bool monster_habitable_feat(EMonsterType mt, EDungeonFeatureType feat);
bool monster_habitable_grid(const Monster* mon, const Vector2Int& pos);
bool monster_habitable_grid(EMonsterType mt, const Vector2Int& pos);
bool has_non_solid_adjacent(Vector2Int pos);
Vector2Int find_newmons_square(EMonsterType mons_class, const Vector2Int &p,
                              int preferred_radius = 2, int max_radius = 2,
                              int exclude_radius = -1,
                              const Actor* in_sight_of = nullptr,
                              bool no_sanctuary = true);
Vector2Int find_newmons_square_contiguous(EMonsterType mons_class,
                                         const Vector2Int &start,
                                         int maxdistance = 3,
                                         bool levelgen=true);

void spawn_random_monsters();

void set_vault_mon_list(const vector<mons_spec> &list);

void setup_vault_mon_list();

Monster* get_free_monster();

void mons_add_blame(Monster* mon, const string &blame_string, bool at_front = false);

void debug_bands();

void replace_boris();

// Active monster band may influence gear generation on band followers.
extern band_type active_monster_band;

#define MON_OOD_KEY "mons_is_ood"

#if TAG_MAJOR_VERSION == 34
#define VAULT_MON_TYPES_KEY   "vault_mon_types"
#define VAULT_MON_BASES_KEY   "vault_mon_bases"
#define VAULT_MON_PLACES_KEY  "vault_mon_places"
#define VAULT_MON_WEIGHTS_KEY "vault_mon_weights"
#define VAULT_MON_BANDS_KEY   "vault_mon_bands"
#endif
