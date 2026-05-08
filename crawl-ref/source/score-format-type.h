/** @file score-format-type.h
 * @brief 得分格式类型枚举
 * @details 定义排行榜的显示格式，从简洁的一行到详细的完整信息。
 */

#pragma once

/** @brief 得分格式类型
 *  @details 控制排行榜的详细程度：简洁格式仅显示一行；常规格式显示两行；详细格式包含日期、神明等全部信息。
 */
enum score_format_type
{
    SCORE_TERSE,                /**< 简洁格式：一行 */
    SCORE_REGULAR,              /**< 常规格式：两行（名称、死因、空行） */
    SCORE_VERBOSE,              /**< 详细格式：全部信息（日期、时间、神明等） */
};
