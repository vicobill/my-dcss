/** @file description-level-type.h
 * @brief 描述层级类型枚举
 * @details 定义物品和实体描述的不同格式级别，用于控制名称显示方式（带冠词、所有格等）。
 */

#pragma once

/** @brief 描述层级类型枚举
 *
 * 控制物品或实体名称的显示格式，包括是否添加冠词、所有格等修饰。
 */
enum description_level_type
{
    DESC_THE,                           /**< 带定冠词"the"的描述 */
    DESC_A,                             /**< 带不定冠词"a/an"的描述 */
    DESC_YOUR,                          /**< 带所有格"your"的描述 */
    DESC_PLAIN,                         /**< 纯名称，无修饰 */
    DESC_ITS,                           /**< 带所有格"its"的描述 */
    DESC_INVENTORY_EQUIP,               /**< 装备栏物品描述格式 */
    DESC_INVENTORY,                     /**< 背包物品描述格式 */

    // 部分物品名称格式
    DESC_BASENAME,                      /**< 物品子类型的基础名称 */
    DESC_QUALNAME,                      /**< 不带冠词、数量和附魔属性的名称 */
    DESC_DBNAME,                        /**< 用于数据库查询物品描述的名称 */

    DESC_NONE                           /**< 无描述 */
};
