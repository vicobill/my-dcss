/** @file movement-type.h
 * @brief 移动类型标志枚举
 * @details 定义移动行为中的各类修饰标志，包括瞬移、有意移动、保持束缚等。
 */

#pragma once

#include "enum.h"

/** @brief 移动类型标志
 *  @details 位掩码形式的移动修饰标志，用于控制移动行为的具体语义和副作用。
 */
enum movement_type_flags
{
    MV_DEFAULT                     = 0,     /**< 无额外标志 */
    MV_TRANSLOCATION            = 1<<0,     /**< 空间瞬移移动，非物理移动 */
    MV_DELIBERATE               = 1<<1,     /**< 角色主动发起的移动（会触发倒钩并减少粘性火焰持续时间，除非同时为瞬移） */
    MV_PRESERVE_CONSTRICTION    = 1<<2,     /**< 不更新或取消移动者正在进行的束缚 */
    MV_ALLOW_OVERLAP            = 1<<3,     /**< 允许怪物/玩家移动到对方当前占据的格子 */
    MV_INTERNAL                 = 1<<4,     /**< 内部进程导致的移动，不应触发移动后效果。对玩家隐含 MV_ALLOW_OVERLAP 并绕过部分校验 */
    MV_NO_MGRID_UPDATE          = 1<<5,     /**< **危险** 不更新怪物的网格位置 */
    MV_NO_TRAVEL_STOP           = 1<<6,     /**< 移动不应自身中断旅行 */
    MV_GOLUBRIA                 = 1<<7,     /**< 通过戈卢布里亚通道进入的移动（以免抵达时再次触发出口导致无限循环） */
    MV_LAST = MV_NO_TRAVEL_STOP,            /**< 最后一个标志 */
};
DEF_BITFIELD(movement_type, movement_type_flags, 6);
COMPILE_CHECK(movement_type::exponent(movement_type::last_exponent)
                                            == movement_type_flags::MV_LAST);
