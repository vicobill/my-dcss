#pragma once

/**
 * @file timed-effect-type.h
 * @brief 定时效果类型
 * @details 定义游戏中的各种定时事件和计时器类型枚举。
 */

#include "tag-version.h"

/**
 * @brief 定时效果类型
 * @details 枚举游戏中所有需要计时追踪的周期性效果，包括尸体腐烂、污染消退、神祇效果、
 *          技能练习、深渊加速等。版本 34 之前包含更多已移除的计时器类型。
 */
enum timed_effect_type
{
    TIMER_CORPSES,           /**< 尸体腐烂计时器 */
#if TAG_MAJOR_VERSION == 34
    TIMER_HELL_EFFECTS,      /**< 地狱效果计时器 */
    TIMER_SICKNESS,          /**< 疾病计时器 */
#endif
    TIMER_CONTAM,             /**< 污染消退计时器 */
#if TAG_MAJOR_VERSION == 34
    TIMER_DETERIORATION,      /**< 恶化计时器 */
#endif
    TIMER_GOD_EFFECTS,       /**< 神祇效果计时器 */
#if TAG_MAJOR_VERSION == 34
    TIMER_SCREAM,             /**< 尖叫计时器 */
    TIMER_FOOD_ROT,           /**< 食物腐烂计时器 */
#endif
    TIMER_PRACTICE,           /**< 技能练习计时器 */
#if TAG_MAJOR_VERSION == 34
    TIMER_LABYRINTH,          /**< 迷宫计时器 */
#endif
    TIMER_ABYSS_SPEED,       /**< 深渊加速计时器 */
    TIMER_JIYVA,              /**< 基瓦计时器 */
    TIMER_EVOLUTION,          /**< 进化计时器 */
#if TAG_MAJOR_VERSION == 34
    TIMER_BRIBE_TIMEOUT,      /**< 贿赂超时计时器 */
#endif
    TIMER_BANE_TRIGGER,      /**< 灾祸触发计时器 */
    NUM_TIMERS,
};
