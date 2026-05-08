#pragma once

/**
 * @file easy-confirm-type.h
 * @brief 简易确认类型枚举定义
 * @details 定义游戏中操作确认的简易程度级别，用于控制需要玩家确认的操作风险等级。
 *          某些危险操作（如喝药水、装备物品等）会根据此类型决定是否需要额外确认。
 */
enum class easy_confirm_type
{
    none,   /**< 无简易确认，所有操作都需要确认 */
    safe,   /**< 安全确认，仅危险操作需要确认 */
    all,    /**< 全部确认，所有操作都视为可能需要确认 */
};
