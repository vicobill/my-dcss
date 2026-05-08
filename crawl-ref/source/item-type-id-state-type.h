/** @file item-type-id-state-type.h
 * @brief 物品类型识别状态定义
 * @details 定义 item_type_id_state_type 枚举，表示物品类型的各种识别状态。
 *          仅在 TAG_MAJOR_VERSION == 34 时有效，属于旧版本兼容代码。
 */

#pragma once

#include "tag-version.h"

#if TAG_MAJOR_VERSION == 34
/** 物品类型识别状态枚举
 *  @details 表示物品的识别进度状态。
 */
enum item_type_id_state_type
{
    ID_UNKNOWN_TYPE = 0,        /**< 未知类型 */
    ID_MON_TRIED_TYPE,          /**< 怪物尝试过该类型 */
    ID_TRIED_TYPE,              /**< 尝试过该类型 */
    ID_TRIED_ITEM_TYPE,         /**< 尝试过该具体物品 */
    ID_KNOWN_TYPE,              /**< 已知类型 */
    NUM_ID_STATE_TYPES          /**< 识别状态类型总数 */
};
#endif
