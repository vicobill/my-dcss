/** @file wizard-option-type.h
 * @brief 巫师模式选项类型
 * @details 定义 wizard_option_type 枚举，控制角色是否以巫师（调试）模式启动。
 */

#pragma once

/** 巫师模式选项类型
 * @details 控制角色是否以巫师模式（用于调试/测试）启动。
 */
enum wizard_option_type
{
    WIZ_NEVER,  /**< 从不启用巫师模式：保护玩家免于意外进入调试模式 */
    WIZ_NO,     /**< 不以巫师模式开始游戏 */
    WIZ_YES,    /**< 以巫师模式开始游戏 */
};
