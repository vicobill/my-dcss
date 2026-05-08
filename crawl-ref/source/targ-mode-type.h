#pragma once

/**
 * @file targ-mode-type.h
 * @brief 目标模式类型
 * @details 定义法术、物品和能力的各种目标选择模式，控制哪些目标可以被选中。
 */

/**
 * @brief 目标模式
 * @details 枚举法术和物品选择目标时可用的各种过滤模式，指定目标可以是友好单位、敌对单位或特定类型的对象。
 */
enum targ_mode_type
{
    TARG_ANY,                  /**< 任意目标 */
    TARG_FRIEND,               /**< 友好目标 */
    TARG_INJURED_FRIEND,       /**< 受伤的友好目标（用于治疗） */
    TARG_HOSTILE,              /**< 敌对目标 */
    TARG_MOVABLE_OBJECT,       /**< 仅可移动物体 */
    TARG_MOBILE_MONSTER,       /**< 非定点的怪物 */
    TARG_NON_ACTOR,            /**< 针对地形或方向的目标 */
    TARG_HOSTILE_OR_EMPTY,     /**< 优先瞄准敌人，但范围内无敌人时瞄准附近空地（白金长矛效果） */
    TARG_NUM_MODES
};
