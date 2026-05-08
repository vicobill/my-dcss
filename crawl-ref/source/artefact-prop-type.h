#pragma once

#include "tag-version.h"

/**
 * @brief 神器属性类型枚举
 * @details 定义了神器（Artefact）和随机神器（Randart）可能具有的属性。
 *          注意：修改此枚举时，请同步更新以下位置：
 *          - artefact.cc 中的 artp_data[] 数组
 *          - describe.cc 中的 _randart_propnames() 函数（顺序无关）
 *          - util/art-data.pl 脚本
 *          - wiz-item.cc 中的 rap_names
 */
enum artefact_prop_type
{
    ARTP_BRAND,              /**< 武器/护甲品牌 */
    ARTP_AC,                 /**< 增加护甲值（AC）*/
    ARTP_EVASION,            /**< 增加闪避值（EV）*/
    ARTP_STRENGTH,           /**< 增加力量（Str）*/
    ARTP_INTELLIGENCE,       /**< 增加智力（Int）*/
    ARTP_DEXTERITY,          /**< 增加灵巧（Dex）*/
    ARTP_FIRE,               /**< 火焰抗性/附魔 */
    ARTP_COLD,               /**< 冰冷抗性/附魔 */
    ARTP_ELECTRICITY,        /**< 电击抗性/附魔 */
    ARTP_POISON,             /**< 毒素抗性/附魔 */
    ARTP_NEGATIVE_ENERGY,    /**< 负能量抗性（死灵）*/
    ARTP_WILLPOWER,          /**< 增加意志力（Will）*/
    ARTP_SEE_INVISIBLE,      /**< 能看见隐形生物 */
    ARTP_INVISIBLE,          /**< 使你隐形 */
    ARTP_FLY,                /**< 飞行能力 */
    ARTP_BLINK,              /**< 随机闪烁能力 */
#if TAG_MAJOR_VERSION == 34
    ARTP_BERSERK,           /**< 狂暴能力 */
#endif
    ARTP_NOISE,              /**< 增加噪音 */
    ARTP_PREVENT_SPELLCASTING,/**< 阻止施法 */
#if TAG_MAJOR_VERSION == 34
    ARTP_CAUSE_TELEPORTATION,/**< 引起随机传送 */
#endif
    ARTP_PREVENT_TELEPORTATION,/**< 阻止传送 */
    ARTP_ANGRY,              /**< 装备时激怒怪物 */
#if TAG_MAJOR_VERSION == 34
    ARTP_METABOLISM,        /**< 新陈代谢（饥饿加速）*/
#endif
    ARTP_CONTAM,             /**< 增加邪污（Contamination）*/
#if TAG_MAJOR_VERSION == 34
    ARTP_ACCURACY,          /**< 增加命中 */
#endif
    ARTP_SLAYING,           /**< 增加杀戮值 */
#if TAG_MAJOR_VERSION == 34
    ARTP_CURSE,             /**< 诅咒 */
#endif
    ARTP_STEALTH,           /**< 增加潜行 */
    ARTP_MAGICAL_POWER,      /**< 增加法术强度（Magical Power）*/
    ARTP_BASE_DELAY,         /**< 改变基础延迟 */
    ARTP_HP,                 /**< 增加生命值（HP）*/
    ARTP_CLARITY,           /**< 清晰（防止混乱）*/
    ARTP_BASE_ACC,           /**< 基础命中值 */
    ARTP_BASE_DAM,           /**< 基础伤害值 */
    ARTP_RMSL,              /**< 远程武器特殊属性 */
#if TAG_MAJOR_VERSION == 34
    ARTP_FOG,                /**< 产生云雾 */
#endif
    ARTP_REGENERATION,       /**< 生命恢复 */
#if TAG_MAJOR_VERSION == 34
    ARTP_SUSTAT,            /**< 维持属性 */
#endif
    ARTP_NO_UPGRADE,        /**< 不可升级 */
    ARTP_RCORR,             /**< 远程武器回正 */
    ARTP_RMUT,              /**< 远程武器变异 */
#if TAG_MAJOR_VERSION == 34
    ARTP_TWISTER,           /**< 旋风效果 */
#endif
    ARTP_CORRODE,           /**< 腐蚀敌人护甲 */
    ARTP_DRAIN,             /**< 抽取敌人生命 */
    ARTP_SLOW,              /**< 减速敌人 */
    ARTP_FRAGILE,           /**< 脆弱（受额外伤害）*/
    ARTP_SHIELDING,         /**< 护盾效果 */
    ARTP_HARM,              /**< 伤害反射 */
    ARTP_RAMPAGING,         /**< 暴走状态 */
    ARTP_ARCHMAGI,          /**< 大法师（Archmagi）效果 */
    ARTP_ENHANCE_CONJ,      /**< 增强 conjuration 法术 */
    ARTP_ENHANCE_HEXES,     /**< 增强 hexes 法术 */
    ARTP_ENHANCE_SUMM,      /**< 增强 summoning 法术 */
    ARTP_ENHANCE_NECRO,     /**< 增强 necromancy 法术 */
    ARTP_ENHANCE_TLOC,      /**< 增强 translocation 法术 */
#if TAG_MAJOR_VERSION == 34
    ARTP_ENHANCE_TMUT,      /**< 增强 transmutation 法术 */
#endif
    ARTP_ENHANCE_FIRE,      /**< 增强火系法术 */
    ARTP_ENHANCE_ICE,       /**< 增强冰系法术 */
    ARTP_ENHANCE_AIR,       /**< 增强气系法术 */
    ARTP_ENHANCE_EARTH,     /**< 增强土系法术 */
    ARTP_ENHANCE_ALCHEMY,   /**< 增强炼金术 */
    ARTP_ACROBAT,           /**< 杂技能力 */
    ARTP_MANA_REGENERATION,  /**< 魔力恢复 */
    ARTP_WIZARDRY,          /**< 巫术（减少法术失败率）*/
    ARTP_ENHANCE_FORGECRAFT,/**< 增强锻造术 */
    ARTP_SILENCE,           /**< 沉默（阻止施法）*/
    ARTP_BANE,              /**< 天敌属性（对特定类型造成额外伤害）*/
    ARTP_NUM_PROPERTIES       /**< 神器属性类型总数 */
};
