#pragma once

/**
 * @file confirm-prompt-type.h
 * @brief 确认提示类型枚举定义
 * @details 定义玩家确认操作的提示行为模式，包括取消、自动拒绝和自动确认三种状态
 */

enum class confirm_prompt_type
{
    cancel,             /**< 自动回答"否"，即禁止操作 */
    prompt,             /**< 弹出提示框等待玩家确认 */
    none,               /**< 自动回答"是" */
};
