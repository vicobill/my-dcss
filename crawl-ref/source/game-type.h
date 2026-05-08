/** @file game-type.h
 * @brief 游戏模式类型定义
 * @details 定义 game_type 枚举，表示游戏的各种模式。注意：从该枚举中移除或重排
 *          枚举值会破坏存档浏览器的兼容性，而不仅仅是存档兼容性。
 */

#pragma once

/** 游戏模式类型枚举
 *  @details 表示游戏的各种运行模式。
 *  @warning 从该枚举中移除或重排枚举值会破坏存档浏览器，而不仅仅是存档兼容性。
 */
enum game_type
{
    GAME_TYPE_UNSPECIFIED,      /**< 未指定 */
    GAME_TYPE_NORMAL,           /**< 普通游戏 */
    GAME_TYPE_TUTORIAL,         /**< 教程 */
    GAME_TYPE_ARENA,            /**< 竞技场 */
    GAME_TYPE_SPRINT,           /**< 冲刺模式 */
    GAME_TYPE_HINTS,            /**< 提示模式 */
    GAME_TYPE_ZOTDEF,           /**< Zot防御模式 */
    GAME_TYPE_INSTRUCTIONS,     /**< 操作说明 */
    GAME_TYPE_HIGH_SCORES,      /**< 高分榜 */
    GAME_TYPE_CUSTOM_SEED,      /**< 自定义种子 */
    GAME_TYPE_DESCENT,          /**< 降阶模式 */
    NUM_GAME_TYPE               /**< 游戏类型总数 */
};
