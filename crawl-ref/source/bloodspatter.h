/**
 * @file
 * @brief Functions for spattering blood all over the place.
 **/

#pragma once

void bleed_onto_floor(const Vector2Int& where, EMonsterType mon, int damage,
                      bool spatter = false,
                      const Vector2Int& from = INVALID_COORD,
                      const bool old_blood = false);
void blood_spray(const Vector2Int& where, EMonsterType mon, int level,
                 int max_ranged = 8);
void generate_random_blood_spatter_on_level(
                                            const map_bitmask *susceptible_area = nullptr);
void bleed_for_makhleb(const Actor& actor);

// Set FPROP_BLOODY after checking bleedability.
bool maybe_bloodify_square(const Vector2Int& where);
