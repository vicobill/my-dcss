/** @file object-selector-type.h
 * @brief 物品选择器枚举
 * @details 定义用于物品选择的各种预设筛选规则，如装备、可附魔、可诅咒等。
 */

#pragma once

/** @brief 物品选择器
 *  @details 预设的物品筛选条件，用于在各种操作中快速选择符合条件的物品（如附魔、诅咒、装备等）。
 */
enum object_selector
{
    OSEL_ANY                     =  -1, /**< 任意物品 */
    OSEL_WIELD                   =  -2, /**< 可装备的武器 */
    OSEL_UNIDENT                 =  -3, /**< 未鉴定物品 */
    OSEL_ENCHANTABLE_ARMOUR      =  -4, /**< 可附魔护甲 */
    OSEL_LAUNCHING               =  -5, /**< 可发射的远程武器 */
    OSEL_EVOKABLE                =  -6, /**< 可激发物品 */
    OSEL_WORN_ARMOUR             =  -7, /**< 已穿戴的护甲 */
    OSEL_CURSED_WORN             =  -8, /**< 已穿戴的诅咒物品 */
    OSEL_BRANDABLE_WEAPON        =  -9, /**< 可附魔属性的武器 */
    OSEL_ENCHANTABLE_WEAPON      = -10, /**< 可附魔加值的武器 */
    OSEL_BLESSABLE_WEAPON        = -11, /**< 可祝福的武器 */
    OSEL_CURSABLE                = -12, /**< 已穿戴且可诅咒的物品 */
    OSEL_UNCURSED_WORN_RINGS     = -13, /**< 已穿戴的未诅咒戒指 */
    OSEL_QUIVER_ACTION           = -14, /**< 箭袋操作 */
    OSEL_EQUIPABLE               = -16, /**< 可装备物品（护甲、珠宝、武器） */
    OSEL_WORN_JEWELLERY_OR_TALISMAN = -17, /**< 已穿戴的珠宝或护符 */
    OSEL_WORN_EQUIPABLE          = -18, /**< 已穿戴的可装备物品 */
    OSEL_WEARABLE                = -19, /**< 可穿戴物品 */
    OSEL_AMULET                  = -20, /**< 项链 */
    OSEL_ARTEFACT_WEAPON         = -21, /**< 神器武器 */
    OSEL_MARKED_ITEMS            = -22, /**< 标记物品 */
    OSEL_JEWELLERY_OR_TALISMAN   = -23, /**< 珠宝或护符 */
    OSEL_GEAR                    = -24, /**< 可装备物品 + 投掷物品 */
    OSEL_EVOKABLE_ALL            = -25, /**< 所有魔杖/小饰物/杂项，无论是否可用 */
};
