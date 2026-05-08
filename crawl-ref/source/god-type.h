#pragma once
/**
 * @file god-type.h
 * @brief 神祇类型枚举定义
 * @details 定义 DCSS 中的所有神祇类型，包括玩家可信仰的神祇以及特殊标记值。
 *          神祇系统涵盖善良、邪恶、中立等多种阵营，以及各自独特的法术和技能。
 */

#include "tag-version.h"

/** 神祇类型枚举 */
enum god_type
{
    GOD_NO_GOD = 0,                /**< 无信仰（默认状态） */
    GOD_ZIN,                       /**< Zin — 秩序与戒律之神 */
    GOD_SHINING_ONE,               /**< Shining One（光辉之主）— 光明与勇气之神 */
    GOD_KIKUBAAQUDGHA,             /**< Kikubaaqudgha（死灵之王）— 死灵术之神 */
    GOD_YREDELEMNUL,               /**< Yredelemnul — 亡魂与奴役之神 */
    GOD_XOM,                       /**< Xom — 混沌与随机之神 */
    GOD_VEHUMET,                    /**< Vehumet — 召唤与元素魔法之神 */
    GOD_OKAWARU,                   /**< Okawaru — 战争与战术之神 */
    GOD_MAKHLEB,                   /**< Makhleb — 毁灭与混乱之神 */
    GOD_SIF_MUNA,                  /**< Sif Muna — 魔法与知识之神 */
    GOD_TROG,                       /**< Trog — 怒火与狂暴之神 */
    GOD_NEMELEX_XOBEH,             /**< Nemelex Xobeh — 运气与牌术之神 */
    GOD_ELYVILON,                  /**< Elyvilon — 和平与治愈之神 */
    GOD_LUGONU,                    /**< Lugonu — 空间与变形之神 */
    GOD_BEOGH,                     /**< Beogh — 兽人领袖之神 */
    GOD_JIYVA,                     /**< Jiyva — 黏液与适应之神 */
    GOD_FEDHAS,                    /**< Fedhas — 自然与植物之神 */
    GOD_CHEIBRIADOS,               /**< Cheibriados — 节律与慢行之神 */
    GOD_ASHENZARI,                 /**< Ashenzari — 预言与束缚之神 */
    GOD_DITHMENOS,                 /**< Dithmenos — 阴影与复仇之神 */
    GOD_GOZAG,                     /**< Gozag — 财富与雇佣之神 */
    GOD_QAZLAL,                    /**< Qazlal — 元素混乱与自然灾难之神 */
    GOD_RU,                         /**< Ru — 试炼与解脱之神 */
#if TAG_MAJOR_VERSION == 34
    GOD_PAKELLAS,                  /**< Pakellas — 过度精通之神（TEMP_MAJOR_VERSION == 34 专用） */
#endif
    GOD_USKAYAW,                   /**< Uskayaw — 戏剧与共情之神 */
    GOD_HEPLIAKLQANA,              /**< Hepliaklqana — 记忆与先祖之神 */
    GOD_WU_JIAN,                   /**< Wu Jian — 武僧与动中悟道之神 */
    GOD_IGNIS,                     /**< Ignis — 火焰与精准之神 */
    NUM_GODS,                      /**< 神祇总数（始终放在最后一位神祇之后） */

    GOD_RANDOM = 100,              /**< 随机选择神祇 */
    GOD_NAMELESS,                  /**< 无名神祇（用于拥有非玩家神祇的怪物） */
    GOD_ECUMENICAL,                /**< 普世信仰（临时标记） */
};
