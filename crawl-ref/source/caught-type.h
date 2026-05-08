#pragma once

/**
 * @brief 被困类型枚举
 * @details 定义了玩家或怪物被困住的状态类型，
 *          包括被蜘蛛网困住、被投掷网困住等情况。
 */
enum caught_type
{
    CAUGHT_NONE,        /**< 未被困住 */
    CAUGHT_WEB,         /**< 被困在蜘蛛网中 */
    CAUGHT_NET,         /**< 被困在投掷网中（网可掉落） */
    CAUGHT_NET_NODROP,  /**< 被困在投掷网中（网不可掉落） */
};
