#pragma once

#include "tag-version.h"

/**
 * @file daction-type.h
 * @brief 区域动作类型枚举定义
 * @details 定义玩家在特定区域执行的关键动作类型，用于追踪和记录重要游戏事件
 */

enum daction_type
{
#if TAG_MAJOR_VERSION == 34
    DACT_ALLY_HOLY,             /**< 神圣盟友动作 */
    DACT_ALLY_UNHOLY_EVIL,      /**< 邪恶盟友动作 */
    DACT_ALLY_UNCLEAN_CHAOTIC,   /**< 污秽混乱盟友动作 */
    DACT_ALLY_SPELLCASTER,       /**< 法术师盟友动作 */
    DACT_ALLY_YRED_RELEASE_SOULS, /**< 邪神Yredelemnul释放灵魂动作 */
#endif
    DACT_ALLY_BEOGH,             /**< 兽神Beogh盟友动作（高阶祭司召唤的半身人或恶魔）*/
    DACT_ALLY_SLIME,             /**< 史莱姆盟友动作 */
    DACT_ALLY_PLANT,             /**< 植物盟友动作 */

    NUM_DACTION_COUNTERS,        /**< 动作计数器总数 */

    // Leave space for new counters, as they need to be at the start.
    DACT_OLD_CHARMD_SOULS_POOF = 16,  /**< 旧版本被魅惑灵魂消失动作 */
#if TAG_MAJOR_VERSION == 34
    DACT_HOLY_NEW_ATTEMPT,       /**< 神圣系新尝试动作 */
#else
    DACT_SLIME_NEW_ATTEMPT,      /**< 史莱姆新尝试动作 */
#endif
#if TAG_MAJOR_VERSION == 34
    DACT_HOLY_PETS_GO_NEUTRAL,   /**< 神圣系宠物变为中立动作 */
    DACT_ALLY_TROG,              /**< 战神Trog盟友动作 */
    DACT_RECLAIM_DECKS,          /**< 回收卡牌动作 */
#endif
    DACT_REAUTOMAP,              /**< 重新自动映射动作 */
    DACT_JIYVA_DEAD,             /**< 史莱姆之神Jiyva死亡动作 */
    DACT_PIKEL_MINIONS,          /**< Pikel随从动作 */
    DACT_ROT_CORPSES,            /**< 尸体腐烂动作 */
#if TAG_MAJOR_VERSION == 34
    DACT_TOMB_CTELE,             /**< 墓穴跨维度传送动作 */
    DACT_SLIME_NEW_ATTEMPT,      /**< 史莱姆新尝试动作 */
#endif
    DACT_KIRKE_HOGS,             /**< 巫师Kirkeman将猪变为人的动作 */
#if TAG_MAJOR_VERSION == 34
    DACT_END_SPIRIT_HOWL,        /**< 终结灵魂嚎叫动作 */
#endif
    DACT_GOLD_ON_TOP,            /**< 金币置于顶上动作 */
    DACT_BRIBE_TIMEOUT,          /**< 贿赂超时动作 */
    DACT_REMOVE_GOZAG_SHOPS,     /**< 移除Gozag商店动作 */
    DACT_SET_BRIBES,             /**< 设置贿赂动作 */
#if TAG_MAJOR_VERSION == 34
    DACT_ALLY_MAKHLEB,           /**< 火焰之神Makhleb盟友动作 */
    DACT_ALLY_SACRIFICE_LOVE,    /**< 牺牲之爱动作 */
#endif
    DACT_ALLY_HEPLIAKLQANA,      /**< 穿越者Hep allies动作 */
    DACT_UPGRADE_ANCESTOR,       /**< 升级祖先动作 */
    DACT_REMOVE_IGNIS_ALTARS,    /**< 移除Ignis祭坛动作 */
    DACT_BEOGH_VENGEANCE_CLEANUP, /**< Beogh复仇清理动作 */
    DACT_BANE_MORTALITY_CLEANUP, /**< 祸根清理动作 */
    NUM_DACTIONS,                /**< 区域动作总数 */
    // If you want to add a new daction, you need to
    // add a corresponding entry to *daction_names[]
    // of dactions.cc to avoid breaking the debug build
};
