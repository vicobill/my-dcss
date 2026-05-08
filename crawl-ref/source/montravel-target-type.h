/** @file montravel-target-type.h
 * @brief 怪物移动目标类型枚举
 * @details 定义怪物在移动时的目标类型，包括前往敌人位置、巡逻点等。
 */

#pragma once

/** @brief 怪物移动目标类型
 *  @details 指定怪物当前移动行为的目标：敌人、巡逻点、水域或不可到达位置。
 */
enum montravel_target_type
{
    MTRAV_NONE = 0,      /**< 无移动目标 */
    MTRAV_FOE,           /**< 正在前往敌人的位置 */
    MTRAV_PATROL,        /**< 正在前往巡逻点 */
    MTRAV_MERFOLK_AVATAR, /**< 人鱼化身正在前往深水区 */
    MTRAV_UNREACHABLE,   /**< 未移动，因为目标不可到达 */
    MTRAV_KNOWN_UNREACHABLE, /**< 同上，且玩家已知晓此情况 */
};
