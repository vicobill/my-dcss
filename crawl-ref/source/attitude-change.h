/**
 * @file attitude-change.h
 * @brief 怪物态度变化相关函数
 * @details 提供怪物态度改变、神祇追随者转换等功能的函数声明，
 *          包括 Fedhas、Beogh、Makhleb 和 Gozag 等神祇的转换机制。
**/

#pragma once

#include "god-type.h"

void mons_att_changed(monster* mons);

void fedhas_neutralise(monster* mons);
void beogh_follower_convert(monster* mons, bool orc_hit = false);
void slime_convert(monster* mons);
void dismiss_god_summons(god_type god);

/** @brief 转换类型 */
enum class conv_t
{
    sight,                 /**< 玩家视野触发 */
    deathbed,              /**< 濒死转化 */
    deathbed_follower,     /**< 追随者濒死转化 */
    vengeance,             /**< 复仇转化 */
    vengeance_follower,    /**< 追随者复仇转化 */
    resurrection,          /**< 复活转化 */
};
void beogh_convert_orc(monster* orc, conv_t conv);
void gozag_set_bribe(monster* traitor);
void gozag_check_bribe(monster* traitor);
void gozag_break_bribe(monster* victim);
void do_conversions(monster* target);
