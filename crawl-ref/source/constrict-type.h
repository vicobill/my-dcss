#pragma once

/**
 * @file constrict-type.h
 * @brief 绞缠类型枚举定义
 * @details 定义游戏中各种导致角色被束缚无法移动的效果类型，包括近战绞缠、荆棘、树根缠绕等
 */

enum constrict_type
{
    CONSTRICT_NONE,      /**< 无绞缠效果 */
    CONSTRICT_MELEE,     /**< 近战攻击导致的绞缠 */
    CONSTRICT_BVC,       /**< 荆棘丛（Backed Violet Candles）效果导致的绞缠 */
    CONSTRICT_ROOTS,     /**< 树根缠绕导致的绞缠 */
    CONSTRICT_ENTANGLE,  /**< 纠缠技能导致的绞缠 */
    NUM_CONSTRICT_TYPES  /**< 绞缠类型总数 */
};
