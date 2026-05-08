#pragma once

/**
 * @file text-tag-type.h
 * @brief 文本标签类型
 * @details 定义地图文本标签的覆盖层级枚举。标签的排序非常重要：较高数值的标签会覆盖较低数值的标签。
 */

/**
 * @brief 文本标签类型
 * @details 控制地图单元格上文本标签的显示优先级。数值高的标签会覆盖数值低的标签。
 *          排序规则：较高数值覆盖较低数值的标签。
 */
enum text_tag_type
{
    TAG_NAMED_MONSTER = 0,  /**< 命名怪物标签 */
    TAG_TUTORIAL      = 1,  /**< 教程标签 */
    TAG_CELL_DESC     = 2,  /**< 单元格描述标签 */
    TAG_MAX,
};
