#pragma once

/**
 * @file char-set-type.h
 * @brief 字符集类型枚举
 * @details 定义游戏中使用的字符集类型，用于控制游戏界面的文字显示方式。
 *          支持不同的字符编码方案以适配不同的终端和显示环境。
 */
enum char_set_type
{
    CSET_DEFAULT,    /**< 默认字符集 */
    CSET_ASCII,      /**< 纯ASCII字符集，使用标准的7位ASCII编码 */
    NUM_CSET         /**< 字符集类型的数量（用于数组大小等） */
};
