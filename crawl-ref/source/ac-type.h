#pragma once

/**
 * @brief 护甲等级类型枚举
 * @details 定义了伤害减免的计算方式，决定了护甲值（AC）对 incoming 伤害的处理方式。
 *          不同的类型适用于不同的伤害场景。
 */
enum class ac_type
{
    none,       /**< 无护甲减免 */
    // These types block small amounts of damage, hardly affecting big hits.
    normal,     /**< 普通减免：对小额伤害减免明显，对大额伤害影响较小 */
    half,       /**< 半额减免：减免效果适中 */
    triple,     /**< 三倍减免：对小额伤害减免极强，对大额伤害几乎无影响 */
    // This one stays fair over arbitrary splits.
    proportional,/**< 比例减免：按伤害比例减免，与伤害大小无关 */
};
