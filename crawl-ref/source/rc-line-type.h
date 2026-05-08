/** @file rc-line-type.h
 * @brief 配置文件行类型定义
 * @details 定义 rc_line_type 枚举，表示配置文件(rc file)中各种行的类型，
 *          用于解析和处理游戏配置指令。
 */

#pragma once

/** 配置文件行类型枚举
 *  @details 表示配置文件(rc file)中不同操作符类型的行，用于配置解析器识别行的语义。
 */
enum rc_line_type
{
    RCFILE_LINE_EQUALS,        /**< 赋值操作：foo = bar */
    RCFILE_LINE_PLUS,          /**< 追加操作：foo += bar */
    RCFILE_LINE_MINUS,         /**< 移除操作：foo -= bar */
    RCFILE_LINE_CARET,         /**< 切换操作：foo ^= bar */
    RCFILE_LINE_DIRECTIVE,     /**< 非选项设置指令（如别名 alias） */
    NUM_RCFILE_LINE_TYPES,     /**< 配置文件行类型总数 */
};
