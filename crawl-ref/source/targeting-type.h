#pragma once

/**
 * @file targeting-type.h
 * @brief 瞄准类型
 * @details 定义法术和物品的瞄准方式，控制玩家可以选择的目标类型和范围行为。
 */

/**
 * @brief 瞄准类型
 * @details 控制法术和物品的瞄准行为枚举。决定是否允许方向/基本方向瞄准、位置瞄准以及距离限制。
 */
enum targeting_type
{
    DIR_NONE,           /**< 位置或基本方向瞄准 */
    DIR_TARGET,         /**< 仅位置瞄准 */
    DIR_ENFORCE_RANGE,  /**< 类似 DIR_TARGET，但距离为硬性限制（禁止 ! 和 @ 瞄准） */
};
