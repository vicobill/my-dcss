#pragma once

/**
 * @file shop-type.h
 * @brief 商店类型
 * @details 定义游戏中各种商店的类型枚举，包括武器店、护甲店、书店等。
 */

#include "tag-version.h"

/**
 * @brief 商店类型
 * @details 枚举所有可用的商店类型。每种商店出售特定类别的物品。
 */
enum shop_type
{
    SHOP_WEAPON,             /**< 武器店 */
    SHOP_ARMOUR,             /**< 护甲店 */
    SHOP_WEAPON_ANTIQUE,     /**< 古董武器店 */
    SHOP_ARMOUR_ANTIQUE,     /**< 古董护甲店 */
    SHOP_GENERAL_ANTIQUE,    /**< 古董杂货店 */
    SHOP_JEWELLERY,          /**< 珠宝店 */
#if TAG_MAJOR_VERSION == 34
    SHOP_EVOKABLES,          /**< 魔杖、法杖和杂项物品店 */
#endif
    SHOP_BOOK,               /**< 书店 */
#if TAG_MAJOR_VERSION == 34
    SHOP_FOOD,               /**< 食品店 */
#endif
    SHOP_DISTILLERY,         /**< 蒸馏店（药水店） */
    SHOP_SCROLL,             /**< 卷轴店 */
    SHOP_GENERAL,            /**< 杂货店 */
    NUM_SHOPS,               /**< 常规商店数量（必须保持最后一个常规成员） */
    SHOP_UNASSIGNED = 100,   /**< 未分配的商店 */
    SHOP_RANDOM,             /**< 随机商店 */
};
