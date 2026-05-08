/** @file level-state-type.h
 * @brief 楼层状态类型定义
 * @details 定义 level_state_type 枚举，以位掩码形式表示楼层的易失性状态和缓存标志。
 */

#pragma once

#include "tag-version.h"

/** 楼层状态标志枚举
 *  @details 使用位掩码表示楼层的各种易失性状态信息。
 */
enum level_state_type
{
    LSTATE_NONE           = 0,        /**< 无特殊状态 */

#if TAG_MAJOR_VERSION == 34
    LSTATE_GOLUBRIA       = (1 << 0), /**< 存在 Golubria 传送陷阱 */
    LSTATE_GLOW_MOLD      = (1 << 1), /**< 存在发光霉菌 */
#endif
    LSTATE_DELETED        = (1 << 2), /**< 该楼层不会被保存 */
    LSTATE_BEOGH          = (1 << 3), /**< 附近可能有兽人祭司 */
    LSTATE_SLIMY_WALL     = (1 << 4), /**< 存在粘液墙 */
    LSTATE_STILL_WINDS    = (1 << 5), /**< 云团生成被禁用 */
    LSTATE_ICY_WALL       = (1 << 6), /**< 存在冰墙 */
};
