/**
 * @file
 * @brief Line-of-sight algorithm.
**/

#pragma once

#include "coord-circle.h"
#include "los-type.h"
#include "losparam.h"

class circle_def;
struct RayDef;

#define EPSILON_VALUE 0.00001

bool double_is_zero(const double x);

void set_los_radius(int r);
int get_los_radius();

// Default bounds that tracks global LOS radius.
#define BDS_DEFAULT (circle_def())

bool find_ray(const Vector2Int& source, const Vector2Int& target,
              RayDef& ray, const opacity_func &opc,
              int range = LOS_MAX_RANGE, bool cycle = false);
bool exists_ray(const Vector2Int& source, const Vector2Int& target,
                const opacity_func &opc, int range = LOS_MAX_RANGE);
EDungeonFeatureType ray_blocker(const Vector2Int& source, const Vector2Int& target);

void fallback_ray(const Vector2Int& source, const Vector2Int& target,
                  RayDef& ray);

bool cell_see_cell_nocache(const Vector2Int& p1, const Vector2Int& p2);

typedef SquareArray<bool, LOS_MAX_RANGE> los_grid;

void clear_rays_on_exit();
void losight(los_grid& sh, const Vector2Int& center,
             const opacity_func &opc = opc_default,
             const circle_def &bds = BDS_DEFAULT);

void los_actor_moved(const Actor* act, const Vector2Int& oldpos);
void los_monster_died(const Monster* mon);
void los_terrain_changed(const Vector2Int& p);
void los_changed();
opacity_type mons_opacity(const Monster* mon, los_type how);
