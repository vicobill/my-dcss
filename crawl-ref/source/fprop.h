#pragma once

#include "enum.h" // DEF_BITFIELD
#include "tag-version.h"

struct Vector2Int;

/**
 * @brief 定义特性属性类型的枚举
 * 
 * 这个枚举用于定义地图方格的各种特性属性，每个特性通过位掩码的方式表示
 */
enum feature_property_type
{
    FPROP_NONE          = 0,          // 无特性
    FPROP_SANCTUARY_1   = (1 << 0),  // 圣所特性1
    FPROP_SANCTUARY_2   = (1 << 2),  // 圣所特性2
    FPROP_BLOODY        = (1 << 3),  // 血腥特性
    FPROP_UNUSED_2      = (1 << 4),  // Used to be 'vault'.
    FPROP_HIGHLIGHT     = (1 << 5),  // Highlight on the X map for debugging.
    // NOTE: Bloody floor and sanctuary are exclusive.
    FPROP_UNUSED        = (1 << 6),  // used to be force_exclude
    FPROP_NO_CLOUD_GEN  = (1 << 7),
    FPROP_NO_TELE_INTO  = (1 << 8),
    FPROP_UNUSED_3      = (1 << 9),  // used to be no_ctele_into

    // Squares that the tide should not affect.
    FPROP_NO_TIDE       = (1 << 10),
#if TAG_MAJOR_VERSION == 34
    FPROP_NO_SUBMERGE   = (1 << 11),    /**< 不可淹没 */
    FPROP_MOLD          = (1 << 12),    /**< 霉菌特性 */
    FPROP_GLOW_MOLD     = (1 << 13),    /**< 发光霉菌特性 */
#endif
    // Immune to spawning jellies and off-level eating.
    FPROP_NO_JIYVA      = (1 << 14),     /**< 无水母特性 */
    // Permanent, unlike map memory.
    FPROP_SEEN_OR_NOEXP = (1 << 15),    /**< 永久可见特性 */
    FPROP_BLOOD_WEST    = (1 << 16),    /**< 血迹向西特性 */
    FPROP_BLOOD_NORTH   = (1 << 17),    /**< 血迹向北特性 */
    FPROP_BLOOD_EAST    = FPROP_BLOOD_WEST | FPROP_BLOOD_NORTH,
    FPROP_OLD_BLOOD     = (1 << 18),    /**< 陈旧血迹特性 */
    FPROP_ICY           = (1 << 19),    /**< 冰封特性 */
    FPROP_BLASPHEMY     = (1 << 20),    /**< 亵渎特性 */
    FPROP_SEISMOROCK    = (1 << 21),     /**< 地震岩石特性 */
    // Don't reveal this tiles when fully mapping a branch on entry
    FPROP_NO_AUTOMAP    = (1 << 22),
};
DEF_BITFIELD(terrain_property_t, feature_property_type);

bool is_sanctuary(const Vector2Int& p);
bool is_bloodcovered(const Vector2Int& p);
bool is_tide_immune(const Vector2Int &p);
feature_property_type str_to_fprop(const string &str);
bool is_icecovered(const Vector2Int& p);
bool is_blasphemy(const Vector2Int& p);
