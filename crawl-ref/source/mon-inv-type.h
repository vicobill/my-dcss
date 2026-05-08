/** @file mon-inv-type.h
 * @brief 怪物背包槽位类型枚举
 * @details 定义怪物的装备槽位，包括武器、护甲、盾牌、魔杖、珠宝等。添加新槽位会破坏存档兼容性。
 */

#pragma once

#include "tag-version.h"

// 添加新槽位会破坏存档，后果自负。
/** @brief 怪物背包槽位类型
 *  @details 枚举怪物身上的装备格位，用于 env.mons[].inv[] 数组索引。
 */
enum mon_inv_type           // env.mons[].inv[]
{
    MSLOT_WEAPON,           /**< 主武器（近战） */
    MSLOT_ALT_WEAPON,       /**< 备用武器：远程武器或双持怪物的第二近战武器 */
    MSLOT_MISSILE,          /**< 弹药 */
#if TAG_MAJOR_VERSION == 34
    MSLOT_ALT_MISSILE,
#endif
    MSLOT_ARMOUR,           /**< 护甲 */
    MSLOT_SHIELD,           /**< 盾牌 */
    MSLOT_WAND,             /**< 魔杖 */
    MSLOT_JEWELLERY,        /**< 珠宝 */
    MSLOT_MISCELLANY,       /**< 杂项 */

    /** 玩家可通过检查怪物观察到的最后一个装备槽位；即进入 monster_info 的最后一个槽位 */
    MSLOT_LAST_VISIBLE_SLOT = MSLOT_MISCELLANY,

#if TAG_MAJOR_VERSION == 34
    MSLOT_POTION,           /**< 药水（旧版本） */
    MSLOT_SCROLL,           /**< 卷轴（旧版本） */
#endif
    MSLOT_GOLD,             /**< 金币 */
    NUM_MONSTER_SLOTS       /**< 背包槽位总数 */
};
