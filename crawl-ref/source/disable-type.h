/** @file disable-type.h
 * @brief 禁用类型枚举
 * @details 定义游戏中各种可被禁用/启用的功能模块，主要用于调试和测试。
 */

#pragma once

/** @brief 禁用类型枚举
 *
 * 用于控制游戏中特定功能的启用或禁用状态，主要用于调试命令和测试场景。
 */
enum disable_type
{
    DIS_SPAWNS,                         /**< 禁用怪物生成 */
    DIS_MON_ACT,                        /**< 禁用怪物行动 */
    DIS_MON_REGEN,                      /**< 禁用怪物生命恢复 */
    DIS_PLAYER_REGEN,                   /**< 禁用玩家生命恢复 */
    DIS_DEATH,                          /**< 禁用死亡判定 */
    DIS_DELAY,                          /**< 禁用行动延迟 */
    DIS_CONFIRMATIONS,                  /**< 禁用确认提示 */
    DIS_AFFLICTIONS,                    /**< 禁用负面状态效果 */
    DIS_MON_SIGHT,                      /**< 禁用怪物视野 */
    DIS_SAVE_CHECKPOINTS,               /**< 禁用存档检查点 */
    NUM_DISABLEMENTS                    /**< 禁用类型总数 */
};
