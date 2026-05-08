/** @file object-class-type.h
 * @brief 物品类别类型枚举
 * @details 定义游戏中所有物品的大类，包括武器、弹药、护甲、药水、卷轴、珠宝、书籍、魔杖等。
 */

#pragma once

#include <cstdint>

#include "tag-version.h"

/** @brief 物品类别类型
 *  @details 用于 env.item[].base_type 字段，标识物品所属的类别。包含随机/未检测等特殊值。
 */
enum object_class_type : uint8_t
{
    OBJ_WEAPONS,
    OBJ_MISSILES,
    OBJ_ARMOUR,
    OBJ_WANDS,
#if TAG_MAJOR_VERSION == 34
    OBJ_FOOD,
#endif
    OBJ_SCROLLS,
    OBJ_JEWELLERY,
    OBJ_POTIONS,
    OBJ_BOOKS,
    OBJ_STAVES,
    OBJ_ORBS,
    OBJ_MISCELLANY,
    OBJ_CORPSES,
    OBJ_GOLD,
#if TAG_MAJOR_VERSION == 34
    OBJ_RODS,
#endif
    OBJ_RUNES,          /**< 符文 */
    OBJ_TALISMANS,      /**< 护符 */
    OBJ_GEMS,           /**< 宝石 */
    OBJ_GIZMOS,         /**< 小装置 */
    OBJ_BAUBLES,        /**< 小饰物 */
    NUM_OBJECT_CLASSES, /**< 物品类别总数 */
    OBJ_UNASSIGNED = 100,   /**< 未分配 */
    OBJ_RANDOM,         /**< 随机子类型，参见 dungeon::items() */
    OBJ_DETECTED,       /**< 未知物品；仅地图上的伪物品 */
};
