/** @file kill-dump-options-type.h
 * @brief 击杀转储选项类型定义
 * @details 定义 kill_dump_options 枚举，表示击杀信息转储时显示地点的详细程度选项。
 */

#pragma once

/** 击杀转储选项枚举
 *  @details 控制击杀信息转储结果中地点信息的详细程度。
 */
enum kill_dump_options
{
    KDO_NO_PLACES,          /**< 完全不显示地点信息 */
    KDO_ONE_PLACE,          /**< 仅对单个击杀和独特怪物显示地点 */
    KDO_ALL_PLACES,         /**< 显示所有可用的地点信息 */
};
