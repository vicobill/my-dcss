#pragma once

/**
 * @file curse-type.h
 * @brief 诅咒类型枚举定义
 * @details 定义元素宗派的诅咒类型，每种诅咒会影响角色使用对应系别法术的能力
 */

enum curse_type
{
    CURSE_MELEE,          /**< 近战诅咒，影响近战武器相关法术 */
    CURSE_FIRST_CURSE = CURSE_MELEE,  /**< 首个诅咒类型的别名 */
    CURSE_RANGED,         /**< 远程诅咒，影响远程武器相关法术 */
    CURSE_ELEMENTS,       /**< 元素诅咒，影响火焰、冰雪、雷电等元素系法术 */
    CURSE_SORCERY,        /**< 魔法诅咒，影响通用魔法系法术 */
    CURSE_COMPANIONS,     /**< 召唤物诅咒，影响召唤同伴相关法术 */
    CURSE_BEGUILING,      /**< 魅惑诅咒，影响魅惑、催眠等控制心智法术 */
    CURSE_SELF,           /**< 自我诅咒，影响作用于自身的法术 */
    CURSE_FORTITUDE,      /**< 坚韧诅咒，影响体质、耐力相关增益法术 */
    CURSE_CUNNING,        /**< 狡黠诅咒，影响智谋、隐形等技巧类法术 */
    CURSE_DEVICES,        /**< 器械诅咒，影响魔法物品、魔杖等使用 */
    NUM_CURSES,           /**< 诅咒类型总数 */
};
