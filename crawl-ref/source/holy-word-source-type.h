/** @file holy-word-source-type.h
 * @brief 圣言来源类型定义
 * @details 定义 holy_word_source_type 枚举，表示圣言效果的各种来源。
 */

#pragma once

/** 圣言来源枚举
 *  @details 表示游戏中圣言(Holy Word)效果的不同来源途径。
 */
enum holy_word_source_type
{
    HOLY_WORD_ZIN,      /**< 以 Zin 之名吟诵产生 */
    HOLY_WORD_TSO,      /**< 以 TSO 之名祝福武器产生 */
    HOLY_WORD_CARD,     /**< 奈梅莱克斯(Nemelex)之怒产生的卡牌效果 */
};
