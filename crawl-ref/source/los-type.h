/** @file los-type.h
 * @brief 视线(LOS)类型定义
 * @details 定义 los_type 枚举，表示游戏中不同类型的视线计算模式，
 *          用于确定方块对视野的阻挡程度。
 */

#pragma once

/** 视线计算模式枚举
 *  @details 表示游戏中视线(LOS)计算的不同模式，通过位掩码组合控制视野穿透规则。
 *  
 *  图例说明：
 *  - o: 不透明(opaque)，T: 透明(transparent)，h: 半透明(half-opaque，两个格子阻挡视线)
 *  - w: FFT_OPAQUE 特征（石墙、关闭的门、树木等）
 *  - g: 玻璃（透明墙壁）
 *  - s: 其他 FFT_SOLID 特征（格栅、雕像/神像、开阔/熔岩海）
 *  - c: 半透明云团（雾等）；灌木丛
 */
enum los_type
{
    LOS_NONE         = 0,        /**< 无不透明阻挡（w:通过 g:通过 s:通过 c:通过） */
    LOS_ARENA        = LOS_NONE, /**< 竞技场模式，同 LOS_NONE */
    LOS_DEFAULT      = (1 << 0), /**< 默认模式（w:不透明 g:透明 s:透明 c:半透明） */
    LOS_NO_TRANS     = (1 << 1), /**< 无透明（w:不透明 g:不透明 s:透明 c:半透明） */
    LOS_SOLID        = (1 << 2), /**< 所有固体阻挡（w:不透明 g:不透明 s:不透明 c:透明） */
    LOS_SOLID_SEE    = (1 << 3), /**< 固体阻挡但可透视（w:不透明 g:不透明 s:不透明 c:半透明） */
};
