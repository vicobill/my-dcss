/** @file mon-dam-level-type.h
 * @brief 怪物伤害等级枚举
 * @details 描述怪物受伤程度的各个等级，影响敌人 HP 颜色显示及文本描述。
 */

#pragma once

// 该枚举需要与 enemy_hp_colour 选项值保持一致，参见
// game_options::update_enemy_hp_colour
/** @brief 怪物伤害等级
 *  @details 从无伤到死亡的逐级伤害描述，用于 UI 显示怪物血量状态。
 */
enum mon_dam_level_type
{
    MDAM_OKAY,              /**< 无伤 */
    MDAM_LIGHTLY_DAMAGED,   /**< 轻伤 */
    MDAM_MODERATELY_DAMAGED, /**< 中等伤害 */
    MDAM_HEAVILY_DAMAGED,   /**< 重伤 */
    MDAM_SEVERELY_DAMAGED,  /**< 严重受伤 */
    MDAM_ALMOST_DEAD,       /**< 濒死 */
    MDAM_DEAD,              /**< 死亡 */
};
