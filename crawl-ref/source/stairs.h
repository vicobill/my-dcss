/**
 * @file
 * @brief Moving between levels.
**/

#pragma once

bool check_next_floor_warning();
void maybe_destroy_shaft(const Vector2Int &p);
LevelId stair_destination(EDungeonFeatureType feat, const string &dst,
                           bool for_real = false);
LevelId stair_destination(Vector2Int pos, bool for_real = false);
void floor_transition(EDungeonFeatureType how,
                      const EDungeonFeatureType whence, LevelId whither,
                      bool forced, bool going_up = false, bool shaft = false,
                      bool update_travel_cache = true);
void take_stairs(EDungeonFeatureType force_stair = DNGN_UNSEEN,
                 bool going_up = false, bool force_known_shaft = false,
                 bool update_travel_cache = true);
void down_stairs(EDungeonFeatureType force_stair = DNGN_UNSEEN,
                 bool force_known_shaft = false, bool update_travel_cache = true);
void up_stairs(EDungeonFeatureType force_stair = DNGN_UNSEEN, bool update_travel_cache = true);
void new_level(bool restore = false);
void leaving_level_now(EDungeonFeatureType stair_used);
void rise_through_ceiling();
LevelId level_above();
