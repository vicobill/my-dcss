#pragma once

/**
 * @file size-part-type.h
 * @brief 身体部位尺寸类型
 * @details 定义生物身体不同部位的尺寸枚举，用于计算闪避和装备适配上不同体型部位的影响。
 */

/**
 * @brief 身体部位尺寸
 * @details 区分生物全身尺寸（用于闪避/目标体积判定）和躯干尺寸（用于装备适配判定，
 *          如半人马/纳迦等混合形态生物）。
 */
enum size_part_type
{
    PSIZE_BODY,         /**< 全身尺寸——用于计算闪避/目标体积 */
    PSIZE_TORSO,        /**< 躯干尺寸——混合形态生物躯干部位的装备适配尺寸 */
};
