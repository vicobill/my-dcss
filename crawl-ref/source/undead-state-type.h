#pragma once

/**
 * @file undead-state-type.h
 * @brief 亡灵状态类型
 * @details 定义生物的不死状态枚举，区分正常存活、完全亡灵和半亡灵状态。
 */

/**
 * @brief 亡灵状态类型
 * @details 标识生物在当前形态下的亡灵属性。影响多种游戏机制，如治疗法术、神圣伤害等。
 */
enum undead_state_type
{
    US_ALIVE = 0,       /**< 正常存活 */
    US_UNDEAD,           /**< 亡灵——食尸鬼和木乃伊 */
    US_SEMI_UNDEAD,      /**< 半亡灵——吸血鬼 */
};
