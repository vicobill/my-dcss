/** @file pronoun-type.h
 * @brief 代词类型定义
 * @details 定义 pronoun_type 枚举，表示代词的各种文法格类型，
 *          用于文本模板中的代词替换。
 */

#pragma once

/** 代词格类型枚举
 *  @details 表示英语代词的各种语法格，用于游戏文本中动态替换正确的代词形式。
 */
enum pronoun_type
{
    PRONOUN_SUBJECTIVE,     /**< 主格（如 he/she/they） */
    PRONOUN_POSSESSIVE,     /**< 所有格（如 his/her/their） */
    PRONOUN_REFLEXIVE,      /**< 反身代词（如 himself/herself/themself） */
    PRONOUN_OBJECTIVE,      /**< 宾格（如 him/her/them） */
    NUM_PRONOUN_CASES       /**< 代词格总数 */
};
