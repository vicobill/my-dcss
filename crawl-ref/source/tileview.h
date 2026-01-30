/**
 * @file
 * @brief Tile functions that modify the tiles or flavours in
 *        the crawl_environment that are shown to the player.
**/

#pragma once

#include "target.h"

struct cloud_info;
struct Vector2Int;
struct dolls_data;
struct ItemDef;
class Monster;
struct tile_flavour;
struct packed_cell;

tileidx_t pick_dngn_tile(tileidx_t idx, int value, int variant = 0);

// Initialize the flavour and the tile env when changing or creating levels.
void tile_new_level(bool first_time, bool init_unseen);

static inline void tile_new_level(bool first_time)
{
    return tile_new_level(first_time, first_time);
}

// Tile flavour

// Set the default type of walls and floors.
void tile_init_default_flavour();
// Get the default types of walls and floors
void tile_default_flv(EBranchType br, tile_flavour &flv);
// Clear the per-cell wall and floor flavours.
void tile_clear_flavour(const Vector2Int &p);
void tile_clear_flavour();
// Initialise types of walls and floors of the entire level using defaults.
void tile_init_flavour();
// Init the flavour of a single cell.
void tile_init_flavour(const Vector2Int &gc, const int domino = -1);
// Draw a halo using 'tile' (which has 9 variations) around any features
// that match target.
void tile_floor_halo(EDungeonFeatureType target, tileidx_t tile);

// Tile view related
void tile_draw_map_cells();
void tile_draw_floor();
void tile_reset_fg(const Vector2Int &gc);
void tile_draw_map_cell(const Vector2Int &gc, bool foreground_only = false);

void tile_apply_animations(tileidx_t bg, tile_flavour *flv);
void tile_apply_properties(const Vector2Int &gc, packed_cell &cell);

void tile_forget_map(const Vector2Int &gc);
