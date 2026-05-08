#pragma once

/**
 * @file torment-source-type.h
 * @brief 折磨伤害来源类型
 * @details 定义游戏中各种造成折磨（痛苦）伤害的来源枚举，用于追踪伤害源头。
 */

/**
 * @brief 折磨来源类型
 * @details 枚举各种能够造成折磨伤害的来源，包括怪物、物品、法术和神祇效果。
 */
enum torment_source_type
{
    TORMENT_LURKING_HORROR = -1,  /**< 潜伏恐魔 */
    TORMENT_CARDS          = -2,  /**< 折磨牌（痛苦象征牌） */
    TORMENT_SCEPTRE        = -3,  /**< 折磨权杖 */
    TORMENT_SCROLL         = -4,  /**< 卷轴 */
    TORMENT_SPELL          = -5,  /**< 法术——SPELL_SYMBOL_OF_TORMENT */
    TORMENT_XOM            = -6,  /**< 索姆效果 */
    TORMENT_KIKUBAAQUDGHA  = -7,  /**< 菊婆婆之古达效果 */
    TORMENT_MISCAST        = -8,  /**< 施法失误 */
    TORMENT_AGONY          = -9,  /**< 痛苦术——SPELL_AGONY */
    TORMENT_CARD_PAIN      = -10, /**< 痛苦牌 */
};
