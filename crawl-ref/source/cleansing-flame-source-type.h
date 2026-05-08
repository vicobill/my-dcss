#pragma once

/**
 * @file cleansing-flame-source-type.h
 * @brief 净化之火来源类型枚举
 * @details 定义净化之火（cleansing flame）的各种来源类型。
 *          净化之火是神圣力量产生的火焰伤害，可由法术、神祇能力或神祇直接效果触发，
 *          用于消灭不死生物和恶魔。
 */
enum class cleansing_flame_source
{
    generic    = -1,    /**< 通用来源，未指定具体类型 */
    spell      = -2,    /**< 法术来源，SPELL_FLAME_OF_CLEANSING 净化之火法术 */
    invocation = -3,    /**< 祈祷能力来源，ABIL_TSO_CLEANSING_FLAME 神圣赞美诗能力 */
    tso        = -4,    /**< 神祇直接效果，欢愉神祇(TSO)的即时神力效果 */
};
