/**
 * @file god-prayer.h
 * @brief 祈祷与献祭系统
 * @details 提供玩家向神灵祈祷、改信以及特殊献祭（如 Zin 什一税）的功能。
 */

#pragma once

#include "god-type.h"

/** @brief 获取神灵对祈祷的反应信息 */
string god_prayer_reaction();
/**
 * @brief 尝试转换信仰
 * @param god 目标神灵
 */
void try_god_conversion(god_type god);

/**
 * @brief Zin 什一税：将物品价值的一定比例贡献给神灵
 * @param item 物品
 * @param quant 数量
 * @param converting 是否在改信过程中
 * @return 贡献的金额
 */
int zin_tithe(const item_def& item, int quant, bool converting = false);
