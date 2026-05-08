#pragma once

/**
 * @file terrain-change-type.h
 * @brief 地形变化类型
 * @details 定义游戏中各种法术、能力或事件导致的地形变化类型枚举。
 */

/**
 * @brief 地形变化类型
 * @details 标识各种来源造成的地形改变。用于追踪和管理不同法术效果（如洪水、墓穴、
 *          沼泽、蛛网等）对地形产生的永久或临时影响。
 */
enum terrain_change_type
{
    TERRAIN_CHANGE_GENERIC,          /**< 通用地形变化 */
    TERRAIN_CHANGE_FLOOD,            /**< 洪水 */
    TERRAIN_CHANGE_TOMB,             /**< 墓穴 */
    TERRAIN_CHANGE_IMPRISON,         /**< 囚禁 */
    TERRAIN_CHANGE_DOOR_SEAL,        /**< 门封 */
    TERRAIN_CHANGE_FORESTED,         /**< 森林化 */
    TERRAIN_CHANGE_BOG,              /**< 沼泽化 */
    TERRAIN_CHANGE_SLIME,            /**< 粘液化 */
    TERRAIN_CHANGE_BINDING_SIGIL,    /**< 束缚符印 */
    TERRAIN_CHANGE_HELLFIRE_MORTAR,  /**< 地狱火迫击炮 */
    TERRAIN_CHANGE_WEBS,             /**< 蛛网 */
    TERRAIN_CHANGE_SPIKE_LAUNCHER,   /**< 尖刺发射器 */
    TERRAIN_CHANGE_RIME_YAK,         /**< 冰霜牦牛 */
    TERRAIN_CHANGE_AQUA_FORM,        /**< 水形态 */
    TERRAIN_CHANGE_GOLUBRIA,         /**< 高卢布利亚变化 */
    TERRAIN_CHANGE_MALIGN_GATEWAY,   /**< 恶意传送门 */
    NUM_TERRAIN_CHANGE_TYPES
};
