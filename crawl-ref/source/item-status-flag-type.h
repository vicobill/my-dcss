/** @file item-status-flag-type.h
 * @brief 物品状态标志枚举
 * @details 定义物品的各种状态标志，包括鉴定状态、诅咒状态、外观描述等，用于 per-item 标志位。
 */

#pragma once

#include "tag-version.h"

/** @brief 物品状态标志类型
 *  @details 用于表示物品的各种状态特性，以位掩码形式组合使用。
 */
enum item_status_flag_type
{
    ISFLAG_IDENTIFIED        = 0x00000001,  /**< 物品已完全鉴定 */
                             //0x00000002,  // 原：ISFLAG_KNOW_TYPE
                             //0x00000004,  // 原：ISFLAG_KNOW_PLUSES
                             //0x00000008,  // 原：ISFLAG_KNOW_PROPERTIES
                             //0x0000000F,  // 原：ISFLAG_IDENT_MASK

    ISFLAG_CURSED            = 0x00000100,  /**< 已诅咒 */
    ISFLAG_HANDLED           = 0x00000200,  /**< 玩家已触碰该物品 */
    ISFLAG_MARKED_FOR_MENU   = 0x00000400,  /**< 标记用于 UI 交换菜单 */
                             //0x00000800,  // 原：ISFLAG_TRIED

    ISFLAG_RANDART           = 0x00001000,  /**< 随机神器（特殊值为种子） */
    ISFLAG_UNRANDART         = 0x00002000,  /**< 固定神器 */
    ISFLAG_ARTEFACT_MASK     = 0x00003000,  /**< 随机或固定神器掩码 */
    ISFLAG_DROPPED           = 0x00004000,  /**< 已丢弃物品（不自动拾取） */
    ISFLAG_THROWN            = 0x00008000,  /**< 已投掷的远程武器 */

    // 以下不需要维持为标志位
    ISFLAG_NO_DESC           = 0x00000000,  /**< 用于清除这些标志 */
    ISFLAG_GLOWING           = 0x00010000,  /**< 武器或护甲发光 */
    ISFLAG_RUNED             = 0x00020000,  /**< 武器或护甲有符文 */
    ISFLAG_EMBROIDERED_SHINY = 0x00040000,  /**< 护甲刺绣/闪亮（取决于子类型） */
    ISFLAG_COSMETIC_MASK     = 0x00070000,  /**< 外观描述掩码 */

    ISFLAG_UNOBTAINABLE      = 0x00080000,  /**< 仅展示用的宝库物品 */

    ISFLAG_MIMIC             = 0x00100000,  /**< 拟态怪 */

    ISFLAG_CHAOTIC           = 0x00200000,  /**< 混沌神器（仅 Xom） */

    ISFLAG_NO_PICKUP         = 0x00400000,  /**< 怪物不会捡起此物品 */

#if TAG_MAJOR_VERSION == 34
    ISFLAG_UNUSED1           = 0x01000000,  /**< 原：ISFLAG_ORCISH（兽人） */
    ISFLAG_UNUSED2           = 0x02000000,  /**< 原：ISFLAG_DWARVEN（矮人） */
    ISFLAG_UNUSED3           = 0x04000000,  /**< 原：ISFLAG_ELVEN（精灵） */
    ISFLAG_RACIAL_MASK       = 0x07000000,  /**< 种族装备类型掩码 */
#endif
    ISFLAG_NOTED_ID          = 0x08000000,
    ISFLAG_NOTED_GET         = 0x10000000,

    ISFLAG_SEEN              = 0x20000000,  /**< 是否已被看到 */
    ISFLAG_SUMMONED          = 0x40000000,  /**< 召唤时生成的物品 */

    ISFLAG_REPLICA           = 0x80000000,  /**< 典范物品的外观描述 */

};
