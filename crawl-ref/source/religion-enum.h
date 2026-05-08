/** @file religion-enum.h
 * @brief 宗教相关枚举与常量
 * @details 定义与宗教系统相关的枚举类型和关键定义，包括虔诚度增益、
 *          什一税状态、以及各神祇专用键值常量。
 */

#pragma once

#include "tag-version.h"

/** 虔诚度增益类型
 * @details 表示玩家通过行动获得虔诚度的程度。
 */
enum piety_gain_t
{
    PIETY_NONE,     /**< 不获得虔诚度 */
    PIETY_SOME,     /**< 获得少量虔诚度 */
    PIETY_LOTS,     /**< 获得大量虔诚度 */
    NUM_PIETY_GAIN
};

/** 什一税状态
 * @details 表示当前的什一税（自动虔诚度捐献）设置状态。
 */
enum tithe_state
{
    TS_DEFAULT,     /**< 未设置状态 */
    TS_NO_PIETY,    /**< 不给予任何虔诚度 */
    TS_FULL_TITHE,  /**< 正常缴纳什一税 */
    TS_NO_TITHE,    /**< 完全不缴纳什一税 */
};

#if TAG_MAJOR_VERSION == 34
enum nemelex_gift_types
{
    NEM_GIFT_ESCAPE = 0,        /**< 逃脱类礼物 */
    NEM_GIFT_DESTRUCTION,       /**< 毁灭类礼物 */
    NEM_GIFT_SUMMONING,         /**< 召唤类礼物 */
    NEM_GIFT_WONDERS,           /**< 奇迹类礼物 */
    NUM_NEMELEX_GIFT_TYPES,
};
#endif

/// 先祖名称键：Hepliaklqana 授予玩家的先祖名称
#define HEPLIAKLQANA_ALLY_NAME_KEY "hepliaklqana_ally_name"
/// 先祖性别键
#define HEPLIAKLQANA_ALLY_GENDER_KEY "hepliaklqana_ally_gender"
/// 先祖职业类型键（monster_type）
#define HEPLIAKLQANA_ALLY_TYPE_KEY "hepliaklqana_ally_type"

/// 自定义怪物性别键
#define MON_GENDER_KEY "mon_gender"
