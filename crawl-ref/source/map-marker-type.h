/** @file map-marker-type.h
 * @brief 地图标记类型定义
 * @details 定义 map_marker_type 枚举，表示地图上的各种标记类型。
 * @warning 改变此枚举的顺序会破坏存档兼容性。
 */

#pragma once

#include "tag-version.h"

/** 地图标记类型枚举
 *  @details 表示地图上可放置的各种功能性标记。
 *  @warning 不能改变此枚举的顺序，否则会破坏存档兼容性。
 */
enum map_marker_type
{
    MAT_FEATURE,                    /**< 标准特征标记 */
    MAT_LUA_MARKER,                 /**< Lua 脚本标记 */
    MAT_CORRUPTION_NEXUS,           /**< 腐化枢纽标记 */
    MAT_WIZ_PROPS,                  /**< 巫师属性标记 */
    MAT_TOMB,                       /**< 墓穴标记 */
#if TAG_MAJOR_VERSION == 34
    MAT_MALIGN_OLD,                 /**< 旧版恶意标记（旧版本兼容） */
    MAT_PHOENIX,                    /**< 凤凰标记（旧版本兼容） */
#endif
    MAT_POSITION,                   /**< 位置标记 */
#if TAG_MAJOR_VERSION == 34
    MAT_DOOR_SEAL,                  /**< 门封标记（旧版本兼容） */
#endif
    MAT_TERRAIN_CHANGE,             /**< 地形变更标记 */
    MAT_CLOUD_SPREADER,             /**< 云团扩散器标记 */
    MAT_HELLFIRE_MORTAR_LAVA,       /**< 地狱火迫击炮熔岩标记 */
    MAT_MALIGN_GATEWAY,             /**< 恶意传送门标记 */
    MAT_ACTIVE_FEATURE,             /**< 活动特征标记 */
    NUM_MAP_MARKER_TYPES,           /**< 地图标记类型总数 */
    MAT_ANY,                        /**< 任意标记类型（用于匹配筛选） */
};
