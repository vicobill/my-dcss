/** @file killer-type.h
 * @brief 杀手类型枚举
 * @details 定义造成伤害或击杀的实体类型，用于 monster_die() 和 thing_thrown 等函数。
 */

#pragma once

#include "tag-version.h"

/** @brief 杀手类型
 *  @details 标识击杀者的身份：玩家、怪物、环境效果等。用于追踪击杀来源。
 */
enum killer_type
{
    KILL_NONE,                         /**< 无击杀者 */
    KILL_YOU,                          /**< 玩家是击杀者 */
    KILL_MON,                          /**< 怪物是击杀者 */
    KILL_YOU_MISSILE,                  /**< 玩家远程击杀 */
    KILL_MON_MISSILE,                  /**< 怪物远程击杀 */
    KILL_YOU_CONF,                     /**< 玩家造成的混乱状态下死亡 */
#if TAG_MAJOR_VERSION == 34
    KILL_MISCAST,                      /**< 法术失误导致 */
#endif
    KILL_NON_ACTOR,                    /**< 非玩家非怪物击杀（如中立云生成器或神祇效果） */
    KILL_RESET,                        /**< 从存在中抹除 */
    KILL_RESET_KEEP_ITEMS,             /**< 类似 KILL_RESET，但掉落物品 */
    KILL_BANISHED,                     /**< 被放逐的怪物 */
#if TAG_MAJOR_VERSION == 34
    KILL_UNSUMMONED,                   /**< 召唤怪物计时器耗尽 */
#endif
    KILL_TIMEOUT,                      /**< 非召唤怪物计时器耗尽 */
    KILL_PACIFIED,                     /**< 仅用于里程碑和笔记 */
    KILL_BOUND,                        /**< 仅用于里程碑和笔记 */
    KILL_SLIMIFIED,                    /**< 仅用于里程碑和笔记 */
    KILL_TENTACLE_CLEANUP,             /**< 防止触手段死亡时无限递归（其他同 KILL_RESET） */
};
