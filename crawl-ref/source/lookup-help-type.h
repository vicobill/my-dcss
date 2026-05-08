/** @file lookup-help-type.h
 * @brief 查询帮助类型定义
 * @details 定义 lookup_help_type 枚举，表示游戏中可通过帮助系统查询内容的类型。
 */

#pragma once

/** 查询帮助类型枚举
 *  @details 标识可通过游戏内置帮助系统查询的具体内容类别。
 */
enum lookup_help_type
{
    LOOKUP_HELP_MONSTER,            /**< 怪物信息 */
    FIRST_LOOKUP_HELP_TYPE = LOOKUP_HELP_MONSTER, /**< 查询帮助类型的起始值 */
    LOOKUP_HELP_SPELL,              /**< 法术信息 */
    LOOKUP_HELP_SKILL,              /**< 技能信息 */
    LOOKUP_HELP_ABILITY,            /**< 能力信息 */
    LOOKUP_HELP_CARD,               /**< 卡牌信息 */
    LOOKUP_HELP_ITEM,               /**< 物品信息 */
    LOOKUP_HELP_FEATURE,            /**< 地形特征信息 */
    LOOKUP_HELP_GOD,                /**< 神祇信息 */
    LOOKUP_HELP_BRANCH,             /**< 分支区域信息 */
    LOOKUP_HELP_CLOUD,              /**< 云团信息 */
    LOOKUP_HELP_PASSIVE,            /**< 被动能力信息 */
    LOOKUP_HELP_STATUS,             /**< 状态效果信息 */
    LOOKUP_HELP_MUTATION,           /**< 变异信息 */
    LOOKUP_HELP_BANE,               /**< 灾祸信息 */
    NUM_LOOKUP_HELP_TYPES           /**< 查询帮助类型总数 */
};
