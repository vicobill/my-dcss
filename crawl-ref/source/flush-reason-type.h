#pragma once
/**
 * @file flush-reason-type.h
 * @brief 消息刷新原因枚举类型
 * @details 定义了导致消息缓冲区刷新（显示等待玩家按键）的各种原因枚举值。
 */

/** 消息刷新原因类型枚举 */
enum flush_reason_type
{
    FLUSH_ON_FAILURE,                  /**< 法术/技能施放失败 */
    FLUSH_BEFORE_COMMAND,              /**< 获取命令之前刷新 */
    FLUSH_FORCE_MORE,                  /**< 强制显示 --more-- 提示 */
    FLUSH_LUA,                         /**< Lua 脚本请求刷新 */
    FLUSH_KEY_REPLAY_CANCEL,          /**< 按键回放被取消 */
    FLUSH_ABORT_MACRO,                 /**< 正在处理的宏出现错误，停止宏处理 */
    FLUSH_REPLAY_SETUP_FAILURE,        /**< 按键回放设置失败 */
    FLUSH_REPEAT_SETUP_DONE,           /**< 命令重复操作宏缓冲区完毕 */
    NUM_FLUSH_REASONS                  /**< 枚举值总数（用于数组大小） */
};
