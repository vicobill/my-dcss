/** @file game-exit-type.h
 * @brief 游戏退出原因类型定义
 * @details 定义 game_exit 枚举，表示游戏退出的各种原因。相关实用函数位于 end.cc，
 *          与之对应的 kill_method_type 定义在 ouch.h 中。
 */

#pragma once

/** 游戏退出原因枚举
 *  @details 表示游戏会话结束的各种原因。
 */
enum class game_exit
{
    unknown,    /**< 未知原因，普通游戏中没有先前的游戏会话。 */
    win,        /**< 获胜 */
    leave,      /**< 离开 */
    quit,       /**< 退出 */
    death,      /**< 死亡 */
    save,       /**< 保存 */
    abort,      /**< 游戏在开始前被中止，例如退出角色选择或中止文本输入时。 */
    crash       /**< 崩溃 */
};
