#pragma once

/**
 * @file size-type.h
 * @brief 体型类型
 * @details 定义游戏中各种生物的体型等级枚举。这些值常用于相对比较（尤其是与 SIZE_MEDIUM 的差值）。
 */

/**
 * @brief 体型大小
 * @details 定义从极小型到巨型的完整体型范围。这些值经常被相对引用（如 delta SIZE_MEDIUM），
 *          用于计算命中率、伤害、装备适配等游戏机制。
 */
enum size_type
{
    SIZE_TINY,              /**< 极小——老鼠/蝙蝠 */
    SIZE_LITTLE,            /**< 很小——妖精 */
    SIZE_SMALL,             /**< 小型——半身人/狗头人 */
    SIZE_MEDIUM,            /**< 中型——人类/精灵/矮人 */
    SIZE_LARGE,             /**< 大型——巨魔/食人魔/半人马/纳迦 */
    SIZE_GIANT,             /**< 巨型——巨人等 */
    NUM_SIZE_LEVELS,
    SIZE_CHARACTER,         /**< 角色体型——变形后体型不变 */
};
