#pragma once

/**
 * @file seen-context-type.h
 * @brief 可见性上下文类型
 * @details 定义怪物被玩家看到的上下文场景，用于记录怪物首次进入视野时的具体情况。
 */

/**
 * @brief 可见性上下文
 * @details 标识怪物被玩家看到时的具体上下文环境，影响初始遭遇信息的处理方式。
 */
enum seen_context_type
{
    SC_NONE,                 /**< 无特殊上下文 */
    SC_NEWLY_SEEN,           /**< 本回合已打印首次遭遇消息 */
    SC_ALREADY_IN_VIEW,      /**< 触发 see_monster 中断时已在视野中 */
    SC_ABYSS,                /**< 深渊中的普通怪物生成 */
    SC_ORBRUN,               /**< 夺宝狂奔时的怪物生成 */
};
