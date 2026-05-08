/**
 * @file
 * @brief Functions for corpse handling.
 **/

#pragma once

/// aut / rot_time_factor = 尸体 "special" 属性的单位
#define ROT_TIME_FACTOR 20

/// 新鲜尸体完全腐烂所需的特殊单位数量
#define FRESHEST_CORPSE 110

bool is_rottable(const item_def &it);

void rot_corpses(int elapsedTime);

bool turn_corpse_into_skeleton(item_def &item);
