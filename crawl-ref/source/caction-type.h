#pragma once

#include "tag-version.h"

/**
 * @brief 计数动作类型枚举
 * @details 定义了游戏中被统计的动作的主要分类，
 *          用于记录玩家的各种行为（攻击、施法、使用物品等）。
 *          每个动作类型还会附带 subtype 和 auxtype 来进一步区分。
 */
enum caction_type    // Primary categorization of counted actions.
{                    // A subtype and auxtype will also be given in each case:
    CACT_MELEE,      ///< 近战攻击：武器子类型或 unrand 索引
                     //   subtype = -1 表示徒手或辅助攻击
                     //   auxtype = -1 表示徒手
                     //   auxtype = unarmed_attack_type 表示辅助攻击
    CACT_FIRE,       ///< 射击：武器子类型或 unrand 索引
    CACT_THROW,      ///< 投掷：auxtype = 物品基础类型，subtype = 物品子类型
    CACT_CAST,       ///< 施法：spell_type
    CACT_INVOKE,     ///< 祈祷：ability_type
    CACT_ABIL,       ///< 使用能力：ability_type
    CACT_EVOKE,      ///< 激活物品：evoc_type 或 unrand 索引
                     //   auxtype = 物品基础类型，subtype = 物品子类型
    CACT_USE,        ///< 使用物品：object_class_type
    CACT_STAB,       ///< 偷袭：stab_type
#if TAG_MAJOR_VERSION == 34
    CACT_EAT,        ///< 进食：food_type，或 subtype = -1 表示尸体
#endif
    CACT_ARMOUR,     ///< 护甲相关：armour 子类型或 subtype = -1 表示无护甲
    CACT_DODGE,      ///< 闪避：dodge_type
    CACT_BLOCK,      ///< 格挡：armour 子类型或 subtype = -1
                     //   auxtype 用于特殊情况（反射、神祇能力、法术等）
#if TAG_MAJOR_VERSION == 34
    CACT_RIPOSTE,    ///< 招架：同 CACT_MELEE
#endif
    CACT_FORM,       ///< 变形：transformation
    CACT_ATTACK,     ///< 攻击计数：attack_count_type
    CACT_DRINK,      ///< 饮用：potion_type
    CACT_READ,       ///< 阅读：scroll_type
    NUM_CACTIONS,    ///< 计数动作类型总数
};

/**
 * @brief 攻击计数类型枚举
 * @details 定义了无法被其他动作计数明确统计的攻击方式。
 *          例如：你已经可以通过法术/能力计数看到
 *          多重攻击或兽性擒拿的次数，这些就不需要额外统计。
 */
enum attack_count_type
{
    ATTACK_NORMAL,       ///< 普通攻击
    ATTACK_LUNGE,       ///< 突刺攻击
    ATTACK_WHIRLWIND,   ///< 旋风攻击
    ATTACK_RIPOSTE,     ///< 招架反击
    ATTACK_SPELLMOTOR,  ///< 法术引擎攻击
    ATTACK_SPELLCLAWS,  ///< 法术利爪攻击
    ATTACK_DRUNKEN_BRAWLING, ///< 醉拳攻击
    ATTACK_SUNDERING,   ///< 裂地攻击
    NUM_ATTACK_COUNT_TYPES, ///< 攻击计数类型总数
};
