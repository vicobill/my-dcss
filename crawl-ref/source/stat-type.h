#pragma once

/**
 * @file stat-type.h
 * @brief 属性类型
 * @details 定义游戏中角色基本属性的枚举，包括力量、智力、敏捷以及特殊属性值。
 */

/**
 * @brief 属性类型
 * @details 标识角色的基本属性。NUM_STATS 表示常规属性数量，之后的值用于特殊效果。
 */
enum stat_type
{
    STAT_STR,       /**< 力量 */
    STAT_INT,       /**< 智力 */
    STAT_DEX,       /**< 敏捷 */
    NUM_STATS,      /**< 属性数量 */
    STAT_ALL,       /**< 所有属性（必须保持在 NUM_STATS 之后） */
    STAT_RANDOM,    /**< 随机属性 */
};
