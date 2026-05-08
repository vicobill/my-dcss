/** @file gender-type.h
 * @brief 性别类型定义
 * @details 定义 gender_type 枚举，表示游戏中的各种性别类型。
 */

#pragma once

/** 性别类型枚举
 *  @details 表示角色或生物的各种性别类别。
 */
enum gender_type
{
    GENDER_NEUTER,      /**< 中性（无性别） */
    GENDER_MALE,        /**< 男性 */
    GENDER_FEMALE,      /**< 女性 */
    GENDER_YOU,         /**< 第二人称，虽非严格性别但用法相近 */
    GENDER_NEUTRAL,     /**< 中立性别 */
    NUM_GENDERS         /**< 性别类型总数 */
};
