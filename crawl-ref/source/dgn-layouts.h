/**
 * @file
 * @brief 地牢基础布局生成函数。
 *
 * 提供标准房间布局、大房间布局和混沌城市布局等基础地牢风格的生成接口。
 **/

#pragma once

#include "enum.h"

/**
 * @brief 生成标准基础地牢布局。
 **/
void dgn_build_basic_level();

/**
 * @brief 生成更大的房间布局。
 **/
void dgn_build_bigger_room_level();

/**
 * @brief 生成混沌城市风格的地牢布局。
 * @param force_wall 强制使用的墙壁特征类型。
 **/
void dgn_build_chaotic_city_level(dungeon_feature_type force_wall);
