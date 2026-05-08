#pragma once

/**
 * @file uncancellable-type.h
 * @brief 不可取消操作类型
 * @details 定义玩家开始后无法取消的各种交互操作枚举，如抽牌、附魔、洗礼等。
 */

#include "tag-version.h"

/**
 * @brief 不可取消操作类型
 * @details 枚举那些一旦开始就不能取消的玩家操作。这些操作需要用户确认或具有不可逆性。
 *          每个枚举值携带一个参数 arg，具体含义见注释。
 */
enum uncancellable_type
{
#if TAG_MAJOR_VERSION == 34
    UNC_ACQUIREMENT,           /**< 获取请求，arg 为 AQ_SCROLL */
#endif
    UNC_DRAW_THREE,            /**< 抽三张牌，arg 忽略 */
    UNC_STACK_FIVE,            /**< 叠五张牌，arg 为叠放牌数 */
#if TAG_MAJOR_VERSION == 34
    UNC_MERCENARY,             /**< 雇佣兵，arg 为怪物 mid */
#endif
    UNC_POTION_PETITION,       /**< 药水请愿，arg 忽略 */
    UNC_CALL_MERCHANT,         /**< 召唤商人，arg 忽略 */

    UNC_ENCHANT_WEAPON,        /**< 附魔武器，arg 忽略 */
    UNC_ENCHANT_ARMOUR,        /**< 附魔护甲，arg 忽略 */
    UNC_BRAND_WEAPON,          /**< 为武器附加品牌，arg 忽略 */
    UNC_AMNESIA,               /**< 遗忘法术，arg 忽略 */
    UNC_BLINKING,              /**< 闪烁，arg 忽略 */
    UNC_IDENTIFY,              /**< 鉴定物品，arg 忽略 */
};
