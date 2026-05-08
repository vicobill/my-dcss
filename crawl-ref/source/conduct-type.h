#pragma once
#include "tag-version.h"

/**
 * @file conduct-type.h
 * @brief 行为准则类型枚举
 * @details 定义玩家在游戏中遵守或违反的各种行为准则（conduct）。
 *          这些行为准则与神祇的喜好密切相关——某些行为会取悦特定的神祇，
 *          而违反则可能导致神祇降罪或失去神恩。
 *
 *          行为准则追踪系统用于记录玩家在游戏中的道德选择和宗教行为，
 *          影响与各神祇的关系以及最终的角色评分。
 */
enum conduct_type
{
    DID_NOTHING,                        /**< 什么都没做（无行为） */
    DID_EVIL,                           /**< 邪恶行为（被善良神祇厌恶） */
    DID_HOLY,                           /**< 神圣行为（使用神圣力量） */
    DID_ATTACK_HOLY,                   /**< 攻击神圣生物 */
    DID_ATTACK_NEUTRAL,                /**< 攻击中立生物 */
    DID_ATTACK_FRIEND,                  /**< 攻击友好生物 */
    DID_KILL_LIVING,                    /**< 杀死活物 */
    DID_KILL_UNDEAD,                    /**< 杀死不死生物 */
    DID_KILL_DEMON,                     /**< 杀死恶魔 */
    DID_KILL_NATURAL_EVIL,              /**< 杀死天生邪恶生物（欢愉神祇TSO） */
    DID_KILL_UNCLEAN,                   /**< 杀死不洁生物（洁净神祇Zin） */
    DID_KILL_CHAOTIC,                   /**< 杀死混沌生物（秩序神祇Zin） */
    DID_KILL_WIZARD,                    /**< 杀死巫师（狂暴之神Trog） */
    DID_KILL_PRIEST,                    /**< 杀死祭司（兽神Beogh） */
    DID_KILL_HOLY,                      /**< 杀死神圣生物 */
    DID_KILL_FAST,                      /**< 杀死快速生物（迟钝之神Cheibriados） */
    DID_BANISH,                          /**< 放逐生物 */
    DID_SPELL_MEMORISE,                 /**< 记忆法术 */
    DID_SPELL_CASTING,                  /**< 施放法术 */
    DID_SPELL_PRACTISE,                 /**< 练习法术 */
    DID_CANNIBALISM,                    /**< 食人行为 */
    DID_DELIBERATE_MUTATING,            /**< 故意诱发变异（洁净神祇Zin） */
    DID_CAUSE_GLOWING,                  /**< 造成发光（洁净神祇Zin相关） */
    DID_UNCLEAN,                        /**< 使用不洁武器或魔法（洁净神祇Zin） */
    DID_CHAOS,                          /**< 使用混沌武器或魔法（秩序神祇Zin） */
#if TAG_MAJOR_VERSION == 34
    DID_DESECRATE_ORCISH_REMAINS,       /**< 亵渎兽人死亡（兽神Beogh，旧版本） */
    DID_KILL_SLIME,                     /**< 杀死史莱姆（黏糊之神Jiyva，旧版本） */
#endif
    DID_HASTY,                          /**< 草率行为（迟钝之神Cheibriados） */
#if TAG_MAJOR_VERSION == 34
    DID_ATTACK_IN_SANCTUARY,            /**< 在圣地中攻击（洁净神祇Zin，旧版本） */
#endif
    DID_KILL_NONLIVING,                 /**< 杀死非生命体 */
    DID_EXPLORATION,                     /**< 探索行为（占卜师Ashenzari，影响愤怒计时器） */
    DID_SEE_MONSTER,                    /**< 看见怪物（欢愉神祇TSO） */
    DID_SACRIFICE_LOVE,                 /**< 牺牲爱（毁灭之神Ru） */
    DID_HURT_FOE,                       /**< 伤害敌人（痛苦之王Uskayaw） */
    DID_WIZARDLY_ITEM,                   /**< 使用巫师物品（狂暴之神Trog） */
    NUM_CONDUCTS                        /**< 行为准则的总数 */
};
