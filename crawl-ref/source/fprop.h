/** @file fprop.h
 * @brief 地形属性标志定义
 * @details 定义 feature_property_type 枚举，用于描述地砖的额外属性，
 *          如血迹、圣域、结冰等状态，以及生成/交互限制。
 */

#pragma once

#include "enum.h" // DEF_BITFIELD
#include "tag-version.h"

struct coord_def;

/** 地形属性类型
 * @details 定义地砖的额外属性标志，用于跟踪地砖的临时或永久状态。
 *          使用位标志组合以支持多种属性共存于同一格。
 */
enum feature_property_type
{
    FPROP_NONE          = 0,                /**< 无特殊属性 */
    FPROP_SANCTUARY_1   = (1 << 0),         /**< 圣域标记 1 */
    FPROP_SANCTUARY_2   = (1 << 2),         /**< 圣域标记 2 */
    FPROP_BLOODY        = (1 << 3),         /**< 地面有血迹 */
    FPROP_UNUSED_2      = (1 << 4),         /**< 未使用（曾是 vault 标记） */
    FPROP_HIGHLIGHT     = (1 << 5),         /**< 在 X 地图上高亮（调试用） */
    // 注意：血迹和圣域互斥
    FPROP_UNUSED        = (1 << 6),         /**< 未使用（曾是 force_exclude） */
    FPROP_NO_CLOUD_GEN  = (1 << 7),         /**< 禁止在此格生成云 */
    FPROP_NO_TELE_INTO  = (1 << 8),         /**< 禁止传送至此格 */
    FPROP_UNUSED_3      = (1 << 9),         /**< 未使用（曾是 no_ctele_into） */

    // 潮汐不应影响的格子
    FPROP_NO_TIDE       = (1 << 10),        /**< 不受潮汐影响 */
#if TAG_MAJOR_VERSION == 34
    FPROP_NO_SUBMERGE   = (1 << 11),        /**< 禁止潜水 */
    FPROP_MOLD          = (1 << 12),        /**< 霉菌覆盖 */
    FPROP_GLOW_MOLD     = (1 << 13),        /**< 发光霉菌覆盖 */
#endif
    // 免疫果冻吞噬和跨层吃掉
    FPROP_NO_JIYVA      = (1 << 14),        /**< JiYva 的果冻无法吞噬此格 */
    // 永久可见，不同于地图记忆
    FPROP_SEEN_OR_NOEXP = (1 << 15),        /**< 已见过或无经验（永久记忆） */
    FPROP_BLOOD_WEST    = (1 << 16),        /**< 血迹西部方向 */
    FPROP_BLOOD_NORTH   = (1 << 17),        /**< 血迹北部方向 */
    FPROP_BLOOD_EAST    = FPROP_BLOOD_WEST | FPROP_BLOOD_NORTH, /**< 血迹东部方向（组合值） */
    FPROP_OLD_BLOOD     = (1 << 18),        /**< 陈旧血迹 */
    FPROP_ICY           = (1 << 19),        /**< 结冰地面 */
    FPROP_BLASPHEMY     = (1 << 20),        /**< 亵渎之地（Yredelemnul 效果） */
    FPROP_SEISMOROCK    = (1 << 21),        /**< 地震岩石标记 */
    // 进入分支完全映射时不显示此格
    FPROP_NO_AUTOMAP    = (1 << 22),        /**< 禁止自动地图显示 */
};
DEF_BITFIELD(terrain_property_t, feature_property_type);

bool is_sanctuary(const coord_def& p);
bool is_bloodcovered(const coord_def& p);
bool is_tide_immune(const coord_def &p);
feature_property_type str_to_fprop(const string &str);
bool is_icecovered(const coord_def& p);
bool is_blasphemy(const coord_def& p);
