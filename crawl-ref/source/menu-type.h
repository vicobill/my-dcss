/** @file menu-type.h
 * @brief 菜单类型定义
 * @details 定义 menu_type 枚举，表示游戏中的各种交互菜单类型。
 */

#pragma once

/** 菜单类型枚举
 *  @details 表示游戏中各种 UI 操作菜单的分类。
 */
enum class menu_type
{
    any = -1,       /**< 任意类型（用于匹配筛选） */

    invlist,        /**< 显示物品清单 */
    describe,       /**< 描述查看 */
    drop,           /**< 丢弃物品 */
    pickup,         /**< 拾取物品 */
    know,           /**< 知识查看 */
    sel_one,        /**< 单选模式 */
};
