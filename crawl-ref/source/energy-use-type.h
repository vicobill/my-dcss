#pragma once

/**
 * @file energy-use-type.h
 * @brief 能量使用类型枚举定义
 * @details 定义游戏中各种动作消耗能量的类型。DCSS采用能量系统控制行动频率，
 *          不同类型的动作消耗不同数量的能量点。怪物和玩家都使用此枚举来
 *          确定每次行动所消耗的能量。
 */
enum energy_use_type
{
    EUT_MOVE,      /**< 移动消耗的能量 */
    EUT_SWIM,      /**< 游泳消耗的能量 */
    EUT_ATTACK,    /**< 攻击消耗的能量 */
    EUT_MISSILE,   /**< 远程攻击消耗的能量 */
    EUT_SPELL,     /**< 施法消耗的能量 */
    EUT_SPECIAL,   /**< 特殊能力消耗的能量 */
    EUT_ITEM,      /**< 使用物品消耗的能量 */
    EUT_PICKUP,    /**< 拾取物品消耗的能量 */
};
