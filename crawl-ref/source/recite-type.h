/** @file recite-type.h
 * @brief 咏唱类型枚举
 * @details 定义 Zin 信仰的咏唱能力所针对的目标类型，包括异端、混沌、不洁和邪恶。
 */

#pragma once

/** @brief 咏唱类型
 *  @details 指定 Zin 咏唱能力作用的对象类型，基于目标的阵营和属性进行判定。
 */
enum recite_type
{
    RECITE_HERETIC,     /**< 异端：不信神者 */
    RECITE_CHAOTIC,     /**< 混沌：侍奉混沌神祇者 */
    RECITE_IMPURE,      /**< 不洁：生命力不纯净者 */
    RECITE_UNHOLY,      /**< 邪恶：邪恶阵营生物 */
    NUM_RECITE_TYPES    /**< 咏唱类型总数 */
};
