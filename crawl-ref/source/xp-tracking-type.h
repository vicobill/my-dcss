/** @file xp-tracking-type.h
 * @brief 经验值跟踪类型
 * @details 定义 xp_tracking_type 枚举，用于在 xp_by_level 转储表中跟踪
 *          怪物经验值的来源分类。
 */

#pragma once

/** 经验值跟踪类型
 * @details 用于 xp_by_level 转储表，记录怪物经验值的来源类型。
 */
enum xp_tracking_type
{
    XP_NON_VAULT,   /**< 怪物作为普通层级怪物或随机生成物产生 */
    XP_VAULT,       /**< 怪物由地图模板（vault）放置 */
    XP_UNTRACKED,   /**< 不追踪此怪物的经验值（例如 Orb 守卫者等） */
};
