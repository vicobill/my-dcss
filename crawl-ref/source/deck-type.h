
/** @file deck-type.h
 * @brief 牌组类型枚举
 * @details 定义游戏中各种牌组（deck）的类型，包括玩家可使用的牌组和神祇惩罚牌组。
 */

#pragma once

/** @brief 牌组类型枚举
 *
 * 用于标识不同类型的牌组，主要用于Nemelex Xobeh神祇相关的卡牌系统。
 */
enum deck_type
{
    DECK_OF_ESCAPE,                     /**< 逃脱牌组 */
    FIRST_PLAYER_DECK = DECK_OF_ESCAPE, /**< 第一个玩家可用牌组 */
    DECK_OF_DESTRUCTION,                /**< 毁灭牌组 */
    DECK_OF_SUMMONING,                  /**< 召唤牌组 */
    LAST_PLAYER_DECK = DECK_OF_SUMMONING, /**< 最后一个玩家可用牌组 */
    DECK_OF_PUNISHMENT,                 /**< 惩罚牌组（神祇惩罚用） */
    DECK_STACK,                         /**< 牌组堆叠（内部使用） */
    NUM_DECKS                           /**< 牌组类型总数 */
};
