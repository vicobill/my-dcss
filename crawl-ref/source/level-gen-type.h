/** @file level-gen-type.h
 * @brief 楼层生成类型定义
 * @details 定义 level_gen_type 枚举，表示 Options.pregeneration 的可能值，
 *          控制楼层的预生成策略。
 */

#pragma once

/** 楼层生成策略枚举
 *  @details 表示 Options.pregeneration 配置项的可选值，控制楼层生成的方式。
 */
enum class level_gen_type
{
    incremental,    /**< 增量生成：按稳定顺序生成楼层，进入新楼层时追赶生成进度 */
    full,           /**< 完整生成：预先生成所有楼层 */
    classic,        /**< 经典模式：进入楼层时按需生成；会破坏种子一致性 */
};
