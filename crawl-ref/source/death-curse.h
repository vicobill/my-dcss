/**
 * @file
 * @brief 死亡诅咒机制：当怪物死亡时对玩家施加诅咒效果。
 * @details 处理木乃伊等怪物死亡时触发的诅咒效果，包括能力下降、负面状态等。
 */

#pragma once

#include "actor.h"

/** @brief 对目标施加死亡诅咒。
 *  @param target 诅咒的目标（通常是玩家）
 *  @param source 诅咒的来源（死亡怪物）
 *  @param cause  诅咒的原因描述
 *  @param severity 诅咒的严重程度
 */
void death_curse(actor& target, actor* source, string cause, int severity);
