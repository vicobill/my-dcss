#pragma once

#include "tag-version.h"

/**
 * @brief 灾祸类型枚举
 * @details 定义了 Ru 神代价机制中的灾祸（Bane）类型。
 *          当玩家承受 Ru 的代价时，会获得对应的灾祸效果。
 *          注意：某些灾祸仅在 TAG_MAJOR_VERSION == 34 时存在。
 */
enum bane_type
{
    BANE_LETHARGY,         /**< 嗜睡：移动速度大幅降低 */
    BANE_HEATSTROKE,      /**< 中暑：受到火焰伤害时经常减速 */
    BANE_SNOW_BLINDNESS,   /**< 雪盲：受到冰冷伤害时经常变弱和致盲 */
    BANE_ELECTROSPASM,     /**< 电击痉挛：受到电击伤害时经常无法移动 */
    BANE_CLAUSTROPHOBIA,  /**< 幽闭恐惧症：在狭窄空间内杀戮和法术强度降低 */
    BANE_STUMBLING,       /**< 蹒跚：在移动或等待的回合闪避大幅降低 */
#if TAG_MAJOR_VERSION == 34
    BANE_RECKLESS_REMOVED,/**< （已移除）鲁莽 */
#endif
    BANE_SUCCOUR,         /**< 援军：击杀怪物时经常治疗附近的敌人 */
    BANE_MULTIPLICITY,    /**< 多重性：视线内的敌人有时会分裂成克隆体 */
    BANE_DILETTANTE,     /**< 半吊子：多种技能的熟练度降低 */
    BANE_PARADOX,         /**< 悖论：发现的敌人有时会触及悖论 */
    BANE_WARDING,         /**< 警戒：遇到的敌人可能对远程伤害免疫 */
    BANE_HUNTED,         /**< 被猎：召唤敌人时，它们会出现在你身边 */
    BANE_MORTALITY,       /**< 凡性：独自受伤时，死神有时会来索取你的命 */

    NUM_BANES,            /**< 灾祸类型总数 */
};

constexpr int BANE_DUR_LONG   = 4000;
constexpr int BANE_DUR_MEDIUM = 2500;
constexpr int BANE_DUR_SHORT  = 1600;

#define CLAUSTROPHOBIA_KEY "claustrophia_stacks"
#define MULTIPLICITY_TIME_KEY "multiplicity_time"
#define DILETTANTE_SKILL_KEY "dilettante_skills"
#define MORTALITY_TIME_KEY "mortality_time"
