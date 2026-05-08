/** @file unique-item-status-type.h
 * @brief 独特物品状态类型
 * @details 定义 unique_item_status_type 枚举，表示游戏中独特物品的当前状态。
 *          用于跟踪每件独特物品是否已生成、丢失或通过非层级生成方式存在。
 */

#pragma once

/** 独特物品状态类型
 * @details 表示游戏中独特神器/物品的当前状态。
 */
enum unique_item_status_type
{
    UNIQ_NOT_EXISTS = 0,            /**< 物品不存在，尚未生成 */
    UNIQ_EXISTS = 1,                /**< 物品存在，已被生成 */
    UNIQ_LOST_IN_ABYSS = 2,         /**< 物品已丢失在深渊中 */
    UNIQ_EXISTS_NONLEVELGEN = 3,    /**< 物品通过非层级生成方式存在（如商店、赐予等） */
};
