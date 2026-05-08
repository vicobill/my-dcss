/** @file wu-jian-attack-type.h
 * @brief 武僧（Wu Jian）攻击类型
 * @details 定义 wu_jian_attack_type 枚举，表示武僧职业（Wu Jian Society）的
 *          各种特殊攻击方式。
 */

#pragma once

/** 武僧攻击类型
 * @details 表示武僧职业角色可以发动的特殊武术攻击类型。
 */
enum wu_jian_attack_type
{
    WU_JIAN_ATTACK_NONE,                /**< 无特殊攻击 */
    WU_JIAN_ATTACK_LUNGE,               /**< 突刺攻击：向敌人方向冲刺并攻击 */
    WU_JIAN_ATTACK_WHIRLWIND,           /**< 旋风斩：旋转攻击周围所有敌人 */
    WU_JIAN_ATTACK_WALL_JUMP,           /**< 壁跳攻击：借助墙壁弹跳突袭敌人 */
    WU_JIAN_ATTACK_TRIGGERED_AUX,       /**< 触发的辅助攻击 */
};
