#pragma once

#include "tag-version.h"

/**
 * @file cloud-type.h
 * @brief 云雾类型枚举
 * @details 定义游戏中各种云雾的类型。云雾是覆盖一定区域的临时效果，
 *          会对进入或停留在其中的生物造成持续伤害或其他效果。
 *          不同类型的云雾具有不同的伤害属性和视觉效果。
 */
enum cloud_type
{
    CLOUD_NONE,              /**< 无云雾 */
    CLOUD_FIRE,              /**< 火焰云，对生物造成火焰伤害 */
    CLOUD_MEPHITIC,          /**< 臭云，使生物暂时迷惑（refract） */
    CLOUD_COLD,              /**< 寒冰云，对生物造成寒冷伤害并可能冻结 */
    CLOUD_POISON,            /**< 毒云，造成毒性伤害 */
    CLOUD_BLACK_SMOKE,        /**< 黑烟，阻挡视线 */
    CLOUD_GREY_SMOKE,         /**< 灰烟，阻挡视线 */
    CLOUD_BLUE_SMOKE,         /**< 蓝烟，阻挡视线 */
    CLOUD_PURPLE_SMOKE,       /**< 紫烟，阻挡视线 */
    CLOUD_TLOC_ENERGY,        /**< 传送能量云，随机传送生物 */
    CLOUD_FOREST_FIRE,        /**< 森林大火，野外区域的火焰云 */
    CLOUD_STEAM,              /**< 蒸汽云，造成烫伤伤害 */
#if TAG_MAJOR_VERSION == 34
    CLOUD_GLOOM,              /**< 忧郁之云（旧版本，幽暗效果） */
#endif
    CLOUD_INK,                /**< 墨汁云，阻挡视线，来自墨鱼等生物 */
    CLOUD_PETRIFY,            /**< 石化云，使生物石化 */
    CLOUD_HOLY,               /**< 神圣云，来自神圣力量的净化之火 */
    CLOUD_MIASMA,             /**< 瘴气云，造成持续腐败伤害 */
    CLOUD_MIST,               /**< 薄雾，轻微阻挡视线 */
    CLOUD_CHAOS,              /**< 混沌云，造成随机效果 */
    CLOUD_RAIN,               /**< 雨云，降雨效果 */
    CLOUD_MUTAGENIC,          /**< 诱变云，可能诱发变异 */
    CLOUD_MAGIC_TRAIL,        /**< 魔力轨迹，魔法能量残留 */
    CLOUD_VORTEX,             /**< 涡流云，旋风效果 */
    CLOUD_DUST,               /**< 尘埃云，刺激性尘埃 */
    CLOUD_SPECTRAL,           /**< 幽灵云，幽灵般的幻象 */
    CLOUD_ACID,               /**< 酸液云，造成酸性伤害 */
    CLOUD_STORM,              /**< 风暴云，电击伤害 */
    CLOUD_MISERY,             /**< 悲惨云，削弱效果 */
    CLOUD_FLUFFY,             /**< 蓬松云，轻柔的视觉效果 */
    CLOUD_XOM_TRAIL,          /**< XOM轨迹，XOM神的随机效果残留 */
    CLOUD_SALT,               /**< 盐云，腐蚀效果 */
    CLOUD_GOLD_DUST,          /**< 金粉云，闪闪发光的视觉效果 */
#if TAG_MAJOR_VERSION == 34
    CLOUD_EMBERS,             /**< 余烬云（旧版本，燃烧余烬） */
#endif
    CLOUD_FLAME,              /**< 普通火焰云 */
    CLOUD_ALCOHOL,            /**< 酒精蒸气云 */
    CLOUD_BLASTMOTES,         /**< 爆破尘粒云 */
    CLOUD_ELECTRICITY,        /**< 电流云，电击伤害 */
    CLOUD_FAINT_MIASMA,       /**< 淡薄瘴气，轻微腐败伤害 */
    CLOUD_MAGNETISED_DUST,    /**< 磁化尘埃 */
    CLOUD_BATS,               /**< 蝙蝠群云，骚扰效果 */
    CLOUD_RUST,               /**< 锈蚀云，腐蚀金属物品 */
    NUM_CLOUD_TYPES,          /**< 云雾类型的总数 */

    // Random per-square.
    CLOUD_RANDOM_SMOKE = 97,  /**< 随机烟尘类型 */
    CLOUD_RANDOM,            /**< 完全随机的云雾类型 */
    CLOUD_DEBUGGING,         /**< 调试用云雾 */
};
