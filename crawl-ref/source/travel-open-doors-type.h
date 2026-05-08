#pragma once

/**
 * @file travel-open-doors-type.h
 * @brief 旅行开门类型
 * @details 定义选项 Options.travel_open_doors 的允许值。原为布尔值，因此 "true" 和 "false"
 *          映射到对应等效值。当枚举值有多个名称时，游戏应首先给出主名称。
 */

/**
 * @brief 旅行开门类型
 * @details 控制自动旅行时如何对待关着的门。此枚举用于 Options.travel_open_doors 配置项。
 *          \c avoid - 避开关着的门；\c approach - 走近关着的门但不开；\c open - 打开关着的门。
 */
enum class travel_open_doors_type
{
    avoid,      /**< 避开关着的门 */
    approach,   /**< 走近关着的门但不打开 */
    open,       /**< 打开关着的门 */
    _false = approach,  /**< 等效于 approach（旧布尔值 false 映射） */
    _true = open,       /**< 等效于 open（旧布尔值 true 映射） */
};
