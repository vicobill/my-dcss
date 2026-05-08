#pragma once

/**
 * @file cursor-type.h
 * @brief 光标类型枚举定义
 * @details 定义游戏中不同场景下使用的光标类型，用于区分鼠标操作、教程引导和地图查看等模式
 */

enum cursor_type
{
    CURSOR_MOUSE,     /**< 鼠标光标，用于常规交互操作 */
    CURSOR_TUTORIAL,  /**< 教程光标，用于新手引导提示 */
    CURSOR_MAP,       /**< 地图光标，用于地图查看和指令输入 */
    CURSOR_MAX,       /**< 光标类型总数（用于数组大小等） */
};
