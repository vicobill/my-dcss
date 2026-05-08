#pragma once

/**
 * @file equipment-slot.h
 * @brief 装备槽位枚举定义
 * @details 定义游戏中角色可使用的所有装备槽位，包括实际槽位和虚拟槽位。
 *          实际槽位对应玩家可以穿戴装备的具体部位，虚拟槽位用于分组
 *          和范围检查。玩家可以在这些槽位装备武器、护甲、饰品等物品。
 */
enum equipment_slot
{

    SLOT_UNUSED,   /**< 未使用的槽位 */

    SLOT_WEAPON,      /**< 武器槽位 */
    SLOT_OFFHAND,     /**< 副手槽位（盾牌等） */
    SLOT_BODY_ARMOUR, /**< 护甲槽位 */
    SLOT_HELMET,      /**< 头盔槽位 */
    SLOT_GLOVES,      /**< 手套槽位 */
    SLOT_BOOTS,       /**< 靴子槽位 */
    SLOT_BARDING,     /**< 护胫槽位（蛇、昆虫等） */
    SLOT_CLOAK,       /**< 披风槽位 */
    SLOT_RING,        /**< 戒指槽位 */
    SLOT_AMULET,      /**< 护符槽位 */
    SLOT_GIZMO,       /**< 小玩意槽位（魔杖等） */

    // Flexible slots.
    SLOT_WEAPON_OR_OFFHAND,     /**< 武器或副手槽位（Coglins种族专用） */
    SLOT_HAUNTED_AUX,           /**< 附身辅助槽位（鬼魂等幽灵生物） */

    SLOT_TWOHANDER_ONLY,        /**< 双手武器专用槽位（堡垒蟹等生物使用） */

    // End of the 'real' equip slots.
    NUM_EQUIP_SLOTS,   /**< 实际装备槽位数量 */

    // These are 'fake' slots that exist as convenient shorthand to group
    // actual slots together.

    SLOT_LOWER_BODY,            /**< 下身槽位（靴子或护胫） */
    SLOT_ALL_ARMOUR,            /**< 所有护甲槽位（主体护甲及所有辅助护甲） */
    SLOT_ALL_AUX_ARMOUR,        /**< 所有辅助护甲槽位（头盔、手套、靴子、披风） */
    SLOT_ALL_JEWELLERY,         /**< 所有饰品槽位（戒指和护符） */
    SLOT_ALL_EQUIPMENT,         /**< 所有已装备物品槽位 */

    SLOT_WEAPON_STRICT,         /**< 严格武器槽位（仅限武器，不含双用途槽位） */

    SLOT_TWOHANDER_OFFHAND,     /**< 双手武器副手槽位（可装备盾牌、Coglin第二武器或堡垒蟹特殊武器） */

    END_OF_SLOTS,   /**< 槽位枚举结束标记 */

    // Range check on 'standard' equipment slots
    SLOT_FIRST_STANDARD = SLOT_WEAPON,  /**< 标准槽位起始 */
    SLOT_LAST_STANDARD = SLOT_GIZMO,   /**< 标准槽位结束 */

    // Range check on normal 'armour' slots
    SLOT_MIN_ARMOUR = SLOT_OFFHAND,     /**< 护甲槽位最小值 */
    SLOT_MAX_ARMOUR = SLOT_CLOAK,       /**< 护甲槽位最大值 */

    // Range check on 'aux' armour
    SLOT_MIN_AUX_ARMOUR = SLOT_HELMET,  /**< 辅助护甲槽位最小值 */
    SLOT_MAX_AUX_ARMOUR = SLOT_CLOAK,   /**< 辅助护甲槽位最大值 */
};
