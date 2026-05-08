/** @file dungeon-char-type.h
 * @brief 地牢字符类型枚举
 * @details 定义地图显示中使用的各种地牢元素和物品的字符表示类型。
 *          这些类型用于控制不同地形、物品和特效在地图上的显示字符。
 * @note 这些类型的顺序非常重要！添加/删除时需同步更新 viewchar.cc。
 */

#pragma once

#include "tag-version.h"

/** @brief 地牢字符类型枚举
 *
 * 定义地图上各种元素（墙壁、门、物品、特效等）的字符显示类型。
 * 用于将游戏内部状态映射到可视字符。
 */
enum dungeon_char_type
{
    DCHAR_WALL,                         /**< 墙壁 */
    DCHAR_PERMAWALL,                    /**< 永久墙壁（不可挖掘） */
    DCHAR_WALL_MAGIC,                   /**< 魔法墙壁 */
    DCHAR_FLOOR,                        /**< 地板 */
    DCHAR_FLOOR_MAGIC,                  /**< 魔法地板 */
    DCHAR_DOOR_OPEN,                    /**< 敞开的门 */
    DCHAR_DOOR_CLOSED,                  /**< 关闭的门 */
    DCHAR_TRAP,                         /**< 陷阱 */
    DCHAR_STAIRS_DOWN,                  /**< 向下楼梯 */
    DCHAR_STAIRS_UP,                    /**< 向上楼梯 */
    DCHAR_GRATE,                        /**< 铁栅栏 */
    DCHAR_ALTAR,                        /**< 祭坛 */
    DCHAR_ARCH,                         /**< 石拱门 */
    DCHAR_FOUNTAIN,                     /**< 喷泉 */
    DCHAR_WAVY,                         /**< 波浪（深水） */
    DCHAR_SHALLOW_WAVY,                 /**< 浅波浪（浅水） */
    DCHAR_STATUE,                       /**< 雕像 */
    DCHAR_INVIS_EXPOSED,                /**< 暴露的隐形生物 */
    DCHAR_ITEM_DETECTED,                /**< 探测到的物品 */
    DCHAR_ITEM_ORB,                     /**< 能量球（Orb） */
    DCHAR_ITEM_RUNE,                    /**< 符文 */
    DCHAR_ITEM_WEAPON,                  /**< 武器 */
    DCHAR_ITEM_ARMOUR,                  /**< 护甲 */
    DCHAR_ITEM_WAND,                    /**< 魔杖 */
#if TAG_MAJOR_VERSION == 34
    DCHAR_ITEM_FOOD,                    /**< 食物（旧版本兼容） */
#endif
    DCHAR_ITEM_SCROLL,                  /**< 卷轴 */
    DCHAR_ITEM_RING,                    /**< 戒指 */
    DCHAR_ITEM_POTION,                  /**< 药水 */
    DCHAR_ITEM_MISSILE,                 /**< 弹药 */
    DCHAR_ITEM_BOOK,                    /**< 书籍 */
    DCHAR_ITEM_STAFF,                   /**< 法杖 */
#if TAG_MAJOR_VERSION == 34
    DCHAR_ITEM_ROD,                     /**< 法杖（旧版本兼容） */
#endif
    DCHAR_ITEM_TALISMAN,                /**< 护身符 */
    DCHAR_ITEM_MISCELLANY,              /**< 杂项物品 */
    DCHAR_ITEM_CORPSE,                  /**< 尸体 */
    DCHAR_ITEM_SKELETON,                /**< 骨架 */
    DCHAR_ITEM_GOLD,                    /**< 金币 */
    DCHAR_ITEM_GEM,                     /**< 宝石 */
    DCHAR_ITEM_BAUBLE,                  /**< 小饰品 */
    DCHAR_ITEM_AMULET,                  /**< 项链 */
    DCHAR_CLOUD,                        /**< 云雾 */
    DCHAR_CLOUD_WEAK,                   /**< 微弱云雾 */
    DCHAR_CLOUD_FADING,                 /**< 消散中的云雾 */
    DCHAR_CLOUD_TERMINAL,               /**< 终末云雾 */
    DCHAR_TREE,                         /**< 树木 */
#if TAG_MAJOR_VERSION == 34
    DCHAR_TELEPORTER,                   /**< 传送器（旧版本兼容） */
#endif
    DCHAR_TRANSPORTER,                  /**< 传送器 */
    DCHAR_TRANSPORTER_LANDING,          /**< 传送器着陆点 */

    DCHAR_SPACE,                        /**< 空白/空格 */
    DCHAR_FIRED_BOLT,                   /**< 发射的弩箭 */
    DCHAR_FIRED_ZAP,                    /**< 发射的能量束 */
    DCHAR_FIRED_BURST,                  /**< 爆炸效果 */
    DCHAR_FIRED_DEBUG,                  /**< 调试发射效果 */
    DCHAR_FIRED_MISSILE,                /**< 发射的导弹 */
    DCHAR_EXPLOSION,                    /**< 爆炸 */

    DCHAR_FRAME_HORIZ,                  /**< 水平边框 */
    DCHAR_FRAME_VERT,                   /**< 垂直边框 */
    DCHAR_FRAME_TL,                     /**< 边框左上角 */
    DCHAR_FRAME_TR,                     /**< 边框右上角 */
    DCHAR_FRAME_BL,                     /**< 边框左下角 */
    DCHAR_FRAME_BR,                     /**< 边框右下角 */

    DCHAR_DRAW_HORIZ,                   /**< 水平绘制线 */
    DCHAR_DRAW_VERT,                    /**< 垂直绘制线 */
    DCHAR_DRAW_SLASH,                   /**< 斜线（/） */
    DCHAR_DRAW_BACKSLASH,               /**< 反斜线（\） */
    DCHAR_DRAW_TL,                      /**< 绘制左上角 */
    DCHAR_DRAW_TR,                      /**< 绘制右上角 */
    DCHAR_DRAW_BL,                      /**< 绘制左下角 */
    DCHAR_DRAW_BR,                      /**< 绘制右下角 */
    DCHAR_DRAW_DOWN,                    /**< 向下箭头 */
    DCHAR_DRAW_UP,                      /**< 向上箭头 */
    DCHAR_DRAW_RIGHT,                   /**< 向右箭头 */
    DCHAR_DRAW_LEFT,                    /**< 向左箭头 */

    NUM_DCHAR_TYPES                     /**< 地牢字符类型总数 */
};
