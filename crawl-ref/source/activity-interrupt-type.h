#pragma once

/**
 * @brief 活动中断类型枚举
 * @details 定义了可以中断玩家当前活动（如旅行、探索、施法等）的事件类型。
 *          注意：修改此枚举时，请同步更新 delay.cc 中的 activity_interrupt_names。
 */
enum class activity_interrupt
{
    force = 0,          /**< 强制中断：强制终止任何可中断的活动。
                            可能产生游戏影响的中断应显式避免此类型。 */
    keypress,           /**< 按键中断（当前未使用）*/
    full_hp,            /**< 生命值回满：玩家生命值完全恢复 */
    full_mp,            /**< 魔力值回满：玩家魔力值完全恢复 */
    ancestor_hp,        /**< 先祖生命回满：玩家的先祖生命值完全恢复 */
    message,            /**< 消息显示：有消息需要显示给玩家 */
    hp_loss,            /**< 生命值流失：玩家受到伤害 */
    see_monster,        /**< 看见怪物：玩家看见了怪物 */
    monster_attacks,     /**< 怪物攻击：怪物发起攻击 */
    hit_monster,        /**< 命中怪物：旅行/探索时命中了隐形怪物 */
    sense_monster,      /**< 感知怪物：任何非命中事件（如探测或开门）
                            揭示了未见怪物的存在 */
    mimic,              /**< 拟态触发：触发了拟态生物 */
    ally_attacked,      /**< 盟友被攻击：玩家的永久盟友在视线外被攻击 */
    abyss_exit_spawned, /**< 深渊出口生成：深渊中生成了出口 */

    // Always the last.
    COUNT               /**< 枚举计数（始终在最后）*/
};
/// @brief 活动中断类型的总数
constexpr int NUM_ACTIVITY_INTERRUPTS
    = static_cast<int>(activity_interrupt::COUNT);
