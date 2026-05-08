/** @file mon-holy-type.h
 * @brief 怪物神圣类型标志枚举
 * @details 定义怪物的神圣/自然/亡灵/恶魔等生命属性类型，用于判定怪物对各种效果的抗性和反应。
 */

#pragma once

#include "enum.h"

/** @brief 怪物神圣类型标志
 *  @details 以位掩码形式标识怪物的生命属性类型，包括神圣、自然、亡灵、恶魔、非生命体和植物。
 */
enum mon_holy_type_flags
{
    MH_NONE              = 0,     /**< 无特殊属性 */
    MH_HOLY              = 1<<0,  /**< 神圣 */
    MH_NATURAL           = 1<<1,  /**< 自然生物 */
    MH_UNDEAD            = 1<<2,  /**< 亡灵 */
    MH_DEMONIC           = 1<<3,  /**< 恶魔 */
    MH_NONLIVING         = 1<<4, /**< 非生命体，如魔像和其他构造体 */
    MH_PLANT             = 1<<5, /**< 植物 */
    MH_LAST = MH_PLANT,
};
DEF_BITFIELD(mon_holy_type, mon_holy_type_flags, 5);
COMPILE_CHECK(mon_holy_type::exponent(mon_holy_type::last_exponent)
                                            == mon_holy_type_flags::MH_LAST);
