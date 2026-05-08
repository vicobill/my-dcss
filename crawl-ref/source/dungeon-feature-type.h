/** @file dungeon-feature-type.h
 * @brief 地牢地形类型枚举
 * @details 定义地牢中所有地形特征类型，包括墙壁、门、楼梯、陷阱、水体、祭坛、传送门等。
 *          这是地图系统的核心枚举，每个地形类型都有特定的游戏机制含义。
 * @note 添加新地形时需同步更新：
 *       - feature-data.h 中的地形数据
 *       - dat/descript/features.txt 中的描述
 *       - terrain.cc 中的 feat_* 函数
 *       - mapdef.cc 中的 _glyph_to_feat() 函数
 *       - docs/develop/levels/syntax.txt 文档
 */

#pragma once

#include "tag-version.h"

/** @brief 地牢地形类型枚举
 *
 * 定义地牢中所有可能的地形特征，每种类型对应特定的地形行为和视觉效果。
 */
enum dungeon_feature_type
{
    DNGN_UNSEEN = 0,                    /**< 未探索区域（必须为0） */
    DNGN_CLOSED_DOOR,                   /**< 关闭的门 */
#if TAG_MAJOR_VERSION > 34
    DNGN_BROKEN_DOOR,                   /**< 破损的门 */
    DNGN_CLOSED_CLEAR_DOOR,             /**< 关闭的透明门 */
    DNGN_BROKEN_CLEAR_DOOR,             /**< 破损的透明门 */
#endif
    DNGN_RUNED_DOOR,                    /**< 符文封印的门 */
#if TAG_MAJOR_VERSION > 34
    DNGN_RUNED_CLEAR_DOOR,              /**< 符文封印的透明门 */
#endif
    DNGN_SEALED_DOOR,                   /**< 密封的门 */
#if TAG_MAJOR_VERSION > 34
    DNGN_SEALED_CLEAR_DOOR,             /**< 密封的透明门 */
#endif
    DNGN_TREE,                          /**< 树木 */
#if TAG_MAJOR_VERSION > 34
    DNGN_MANGROVE,                      /**< 红树林（沼泽地形树木） */
    DNGN_DEMONIC_TREE,                  /**< 恶魔树（深渊和 Pandemonium 使用） */
    DNGN_PETRIFIED_TREE,                /**< 石化树（可用岩石爆裂术破坏） */
#endif

    // 墙壁类型
    DNGN_METAL_WALL,                    /**< 金属墙 */
    DNGN_CRYSTAL_WALL,                  /**< 水晶墙 */
    DNGN_ROCK_WALL,                     /**< 岩石墙 */
    DNGN_SLIMY_WALL,                    /**< 黏液墙 */
    DNGN_STONE_WALL,                    /**< 石墙 */
    DNGN_PERMAROCK_WALL,                /**< 永久岩石墙（不可挖掘） */
    DNGN_CLEAR_ROCK_WALL,               /**< 透明岩石墙 */
    DNGN_CLEAR_STONE_WALL,              /**< 透明石墙 */
    DNGN_CLEAR_PERMAROCK_WALL,          /**< 透明永久岩石墙 */

#if TAG_MAJOR_VERSION > 34
    DNGN_FRIGID_WALL,                   /**< 寒冷墙壁 */
#endif

    DNGN_GRATE,                         /**< 铁栅栏 */

    // 其他固体地形
    DNGN_OPEN_SEA,                      /**< 开阔海域（Shoals 永久岩石等价物） */
    DNGN_LAVA_SEA,                      /**< 熔岩海（Gehenna 永久岩石等价物） */
#if TAG_MAJOR_VERSION > 34
    DNGN_ENDLESS_SALT,                  /**< 无尽盐原（Desolation 永久岩石等价物） */
#endif
    DNGN_ORCISH_IDOL,                   /**< 兽人神像 */
#if TAG_MAJOR_VERSION > 34
    DNGN_METAL_STATUE,                  /**< 金属雕像（Vault 非岩石雕像） */
    DNGN_ZOT_STATUE,                    /**< Zot 雕像（能量球守护者） */
#endif
    DNGN_GRANITE_STATUE,                /**< 花岗岩雕像 */
    DNGN_MALIGN_GATEWAY,                /**< 邪恶传送门 */

#if TAG_MAJOR_VERSION == 34
    DNGN_LAVA            = 30,          /**< 熔岩（旧版本兼容） */
#else
    DNGN_LAVA,                          /**< 熔岩 */
#endif
    DNGN_DEEP_WATER,                    /**< 深水 */

    DNGN_SHALLOW_WATER,                 /**< 浅水 */
#if TAG_MAJOR_VERSION > 34
    DNGN_MUD,                           /**< 泥浆（Leda's Unmaking 法术效果） */
    DNGN_TOXIC_BOG,                     /**< 毒沼（Eringya's Noxious Bog 法术效果） */
    DNGN_BINDING_SIGIL,                 /**< 束缚印记（Sigil of Binding） */
#endif

    DNGN_FLOOR,                         /**< 地板 */
    DNGN_OPEN_DOOR,                     /**< 敞开的门 */
#if TAG_MAJOR_VERSION > 34
    DNGN_OPEN_CLEAR_DOOR,               /**< 敞开的透明门 */
#endif

#if TAG_MAJOR_VERSION == 34
    DNGN_TRAP_MECHANICAL,               /**< 机械陷阱（旧版本兼容） */
#endif
    DNGN_TRAP_TELEPORT,                 /**< 传送陷阱 */
#if TAG_MAJOR_VERSION > 34
    DNGN_TRAP_TELEPORT_PERMANENT,       /**< 永久传送陷阱 */
#endif
    DNGN_TRAP_SHAFT,                    /**< 竖井陷阱 */
    DNGN_TRAP_WEB,                      /**< 蛛网陷阱 */
#if TAG_MAJOR_VERSION > 34
    DNGN_TRAP_TYRANT,                   /**< 暴君陷阱 */
    DNGN_TRAP_ARCHMAGE,                 /**< 大法师陷阱 */
    DNGN_TRAP_HARLEQUIN,                /**< 小丑陷阱 */
    DNGN_TRAP_DEVOURER,                 /**< 吞噬者陷阱 */
    DNGN_TRAP_ALARM,                    /**< 警报陷阱 */
    DNGN_TRAP_ZOT,                      /**< Zot 陷阱 */
    DNGN_TRAP_DISPERSAL,                /**< 驱散陷阱 */
    DNGN_TRAP_DISPERSAL_INACTIVE,       /**< 未激活的驱散陷阱 */
    DNGN_PASSAGE_OF_GOLUBRIA,           /**< Golubria 通道 */
#endif
#if TAG_MAJOR_VERSION > 34
    DNGN_TRAP_NET,                      /**< 网陷阱 */
    DNGN_TRAP_PLATE,                    /**< 压力板陷阱 */
    DNGN_SPIKE_LAUNCHER,                /**< 尖刺发射器 */
    DNGN_ORB_DAIS,                      /**< 能量球台座 */
    DNGN_MOULD_PATCH,                   /**< 霉菌斑块 */
#endif
#if TAG_MAJOR_VERSION == 34
    DNGN_UNDISCOVERED_TRAP,             /**< 未发现的陷阱（旧版本兼容） */
#endif

    DNGN_ENTER_SHOP,                    /**< 商店入口 */
    DNGN_ABANDONED_SHOP,                /**< 废弃商店 */
#if TAG_MAJOR_VERSION > 34
    DNGN_PURIFIED_MUTATION_CATALYST,    /**< 净化变异催化剂 */
#endif

    DNGN_STONE_STAIRS_DOWN_I,           /**< 石质下行楼梯 I */
    DNGN_STONE_STAIRS_DOWN_II,          /**< 石质下行楼梯 II */
    DNGN_STONE_STAIRS_DOWN_III,         /**< 石质下行楼梯 III */
    DNGN_ESCAPE_HATCH_DOWN,             /**< 下行逃生舱口 */

    // 对应上行楼梯（顺序必须与下行一致）
    DNGN_STONE_STAIRS_UP_I,             /**< 石质上行楼梯 I */
    DNGN_STONE_STAIRS_UP_II,            /**< 石质上行楼梯 II */
    DNGN_STONE_STAIRS_UP_III,           /**< 石质上行楼梯 III */
    DNGN_ESCAPE_HATCH_UP,               /**< 上行逃生舱口 */

#if TAG_MAJOR_VERSION > 34
    DNGN_TRANSPORTER,                   /**< 传送器 */
    DNGN_TRANSPORTER_LANDING,           /**< 传送器着陆点 */
#endif

    // 各种地狱之门
    DNGN_ENTER_DIS,                     /**< 进入 Dis */
    DNGN_ENTER_GEHENNA,                 /**< 进入 Gehenna */
    DNGN_ENTER_COCYTUS,                 /**< 进入 Cocytus */
    DNGN_ENTER_TARTARUS,                /**< 进入 Tartarus */
#if TAG_MAJOR_VERSION > 34
    DNGN_EXIT_DIS,                      /**< 离开 Dis */
    DNGN_EXIT_GEHENNA,                  /**< 离开 Gehenna */
    DNGN_EXIT_COCYTUS,                  /**< 离开 Cocytus */
    DNGN_EXIT_TARTARUS,                 /**< 离开 Tartarus */
#endif
    DNGN_ENTER_ABYSS,                   /**< 进入深渊 */
    DNGN_EXIT_ABYSS,                    /**< 离开深渊 */
    DNGN_STONE_ARCH,                    /**< 石拱门 */
    DNGN_ENTER_PANDEMONIUM,             /**< 进入 Pandemonium */
    DNGN_EXIT_PANDEMONIUM,              /**< 离开 Pandemonium */
    DNGN_TRANSIT_PANDEMONIUM,           /**< Pandemonium 中转点 */
    DNGN_EXIT_DUNGEON,                  /**< 离开地牢（胜利出口） */
    DNGN_EXIT_THROUGH_ABYSS,            /**< 通过深渊离开 */
    DNGN_EXIT_HELL,                     /**< 离开地狱 */
    DNGN_ENTER_HELL,                    /**< 进入地狱 */
#if TAG_MAJOR_VERSION == 34
    DNGN_ENTER_LABYRINTH,               /**< 进入迷宫（旧版本兼容） */
    DNGN_TELEPORTER,                    /**< 传送器（旧版本兼容） */
    DNGN_ENTER_PORTAL_VAULT,            /**< 进入传送门宝库（旧版本兼容） */
    DNGN_EXIT_PORTAL_VAULT,             /**< 离开传送门宝库（旧版本兼容） */
#endif
    DNGN_EXPIRED_PORTAL,                /**< 过期的传送门 */

    // 各分支入口
#if TAG_MAJOR_VERSION == 34
    DNGN_ENTER_DWARF,                   /**< 进入矮人城（旧版本兼容） */
#endif
    DNGN_ENTER_ORC,                     /**< 进入兽人矿坑 */
    DNGN_ENTER_LAIR,                    /**< 进入巢穴 */
    DNGN_ENTER_SLIME,                   /**< 进入史莱姆坑 */
    DNGN_ENTER_VAULTS,                  /**< 进入宝库 */
    DNGN_ENTER_CRYPT,                   /**< 进入墓穴 */
#if TAG_MAJOR_VERSION == 34
    DNGN_ENTER_BLADE,                   /**< 进入刀刃迷宫（旧版本兼容） */
#endif
    DNGN_ENTER_ZOT,                     /**< 进入 Zot */
    DNGN_ENTER_TEMPLE,                  /**< 进入神庙 */
    DNGN_ENTER_SNAKE,                   /**< 进入蛇坑 */
    DNGN_ENTER_ELF,                     /**< 进入精灵大厅 */
    DNGN_ENTER_TOMB,                    /**< 进入古墓 */
    DNGN_ENTER_SWAMP,                   /**< 进入沼泽 */
    DNGN_ENTER_SHOALS,                  /**< 进入浅滩 */
    DNGN_ENTER_SPIDER,                  /**< 进入蜘蛛巢 */
#if TAG_MAJOR_VERSION == 34
    DNGN_ENTER_FOREST,                  /**< 进入森林（旧版本兼容） */
#endif
    DNGN_ENTER_DEPTHS,                  /**< 进入深渊层 */

    // 各分支出口
    // 顺序必须与入口一致
#if TAG_MAJOR_VERSION == 34
    DNGN_EXIT_DWARF,                    /**< 离开矮人城（旧版本兼容） */
#endif
    DNGN_EXIT_ORC,                      /**< 离开兽人矿坑 */
    DNGN_EXIT_LAIR,                     /**< 离开巢穴 */
    DNGN_EXIT_SLIME,                    /**< 离开史莱姆坑 */
    DNGN_EXIT_VAULTS,                   /**< 离开宝库 */
    DNGN_EXIT_CRYPT,                    /**< 离开墓穴 */
#if TAG_MAJOR_VERSION == 34
    DNGN_EXIT_BLADE,                    /**< 离开刀刃迷宫（旧版本兼容） */
#endif
    DNGN_EXIT_ZOT,                      /**< 离开 Zot */
    DNGN_EXIT_TEMPLE,                   /**< 离开神庙 */
    DNGN_EXIT_SNAKE,                    /**< 离开蛇坑 */
    DNGN_EXIT_ELF,                      /**< 离开精灵大厅 */
    DNGN_EXIT_TOMB,                     /**< 离开古墓 */
    DNGN_EXIT_SWAMP,                    /**< 离开沼泽 */
    DNGN_EXIT_SHOALS,                   /**< 离开浅滩 */
    DNGN_EXIT_SPIDER,                   /**< 离开蜘蛛巢 */
#if TAG_MAJOR_VERSION == 34
    DNGN_EXIT_FOREST,                   /**< 离开森林（旧版本兼容） */
#endif
    DNGN_EXIT_DEPTHS,                   /**< 离开深渊层 */

    DNGN_ALTAR_ZIN,                     /**< Zin 神祇祭坛 */
    DNGN_ALTAR_SHINING_ONE,             /**< The Shining One 神祇祭坛 */
    DNGN_ALTAR_KIKUBAAQUDGHA,           /**< Kikubaaqudgha 神祇祭坛 */
    DNGN_ALTAR_YREDELEMNUL,             /**< Yredelemnul 神祇祭坛 */
    DNGN_ALTAR_XOM,                     /**< Xom 神祇祭坛 */
    DNGN_ALTAR_VEHUMET,                 /**< Vehumet 神祇祭坛 */
    DNGN_ALTAR_OKAWARU,                 /**< Okawaru 神祇祭坛 */
    DNGN_ALTAR_MAKHLEB,                 /**< Makhleb 神祇祭坛 */
    DNGN_ALTAR_SIF_MUNA,                /**< Sif Muna 神祇祭坛 */
    DNGN_ALTAR_TROG,                    /**< Trog 神祇祭坛 */
    DNGN_ALTAR_NEMELEX_XOBEH,           /**< Nemelex Xobeh 神祇祭坛 */
    DNGN_ALTAR_ELYVILON,                /**< Elyvilon 神祇祭坛 */
    DNGN_ALTAR_LUGONU,                  /**< Lugonu 神祇祭坛 */
    DNGN_ALTAR_BEOGH,                   /**< Beogh 神祇祭坛 */
    DNGN_ALTAR_JIYVA,                   /**< Jiyva 神祇祭坛 */
    DNGN_ALTAR_FEDHAS,                  /**< Fedhas 神祇祭坛 */
    DNGN_ALTAR_CHEIBRIADOS,             /**< Cheibriados 神祇祭坛 */
    DNGN_ALTAR_ASHENZARI,               /**< Ashenzari 神祇祭坛 */
    DNGN_ALTAR_DITHMENOS,               /**< Dithmenos 神祇祭坛 */
#if TAG_MAJOR_VERSION > 34
    DNGN_ALTAR_GOZAG,                   /**< Gozag 神祇祭坛 */
    DNGN_ALTAR_QAZLAL,                  /**< Qazlal 神祇祭坛 */
    DNGN_ALTAR_RU,                      /**< Ru 神祇祭坛 */
    DNGN_ALTAR_USKAYAW,                 /**< Uskayaw 神祇祭坛 */
    DNGN_ALTAR_HEPLIAKLQANA,            /**< Hepliaklqana 神祇祭坛 */
    DNGN_ALTAR_WU_JIAN,                 /**< Wu Jian 神祇祭坛 */
    DNGN_ALTAR_IGNIS,                   /**< Ignis 神祇祭坛 */
    DNGN_ALTAR_ECUMENICAL,              /**< 普世祭坛 */
#endif

    DNGN_FOUNTAIN_BLUE,                 /**< 蓝色喷泉 */
    DNGN_FOUNTAIN_SPARKLING,            /**< 闪光喷泉（魔法喷泉） */
    DNGN_FOUNTAIN_BLOOD,                /**< 血喷泉 */
#if TAG_MAJOR_VERSION > 34
    DNGN_FOUNTAIN_EYES,                 /**< 眼睛喷泉 */
#endif
#if TAG_MAJOR_VERSION == 34
    DNGN_DRY_FOUNTAIN_BLUE,             /**< 干涸蓝色喷泉（旧版本兼容） */
    DNGN_DRY_FOUNTAIN_SPARKLING,        /**< 干涸闪光喷泉（旧版本兼容） */
    DNGN_DRY_FOUNTAIN_BLOOD,            /**< 干涸血喷泉（旧版本兼容） */
#endif
    DNGN_DRY_FOUNTAIN,                  /**< 干涸喷泉 */
#if TAG_MAJOR_VERSION > 34
    DNGN_CACHE_OF_BAKED_GOODS,          /**< 烘焙食品储藏 */
    DNGN_CACHE_OF_FRUIT,                /**< 水果储藏 */
    DNGN_CACHE_OF_MEAT,                 /**< 肉类储藏 */
    DNGN_DECORATIVE_FLOOR,              /**< 装饰地板（重定义占位符） */
    DNGN_RUNELIGHT,                     /**< 符文光芒 */
#endif

    // 不应出现在 env.grid() 中的虚拟地形
    DNGN_EXPLORE_HORIZON,               /**< 探索地平线（重定义占位符） */
#if TAG_MAJOR_VERSION > 34
    DNGN_TRAVEL_TRAIL,                  /**< 行走路径（重定义占位符） */
#endif

    DNGN_UNKNOWN_ALTAR,                 /**< 未知祭坛 */
    DNGN_UNKNOWN_PORTAL,                /**< 未知传送门 */

    DNGN_ABYSSAL_STAIR,                 /**< 深渊楼梯 */
#if TAG_MAJOR_VERSION == 34
    DNGN_BADLY_SEALED_DOOR,             /**< 密封不良的门（旧版本兼容） */
#endif

    DNGN_SEALED_STAIRS_UP,              /**< 密封的上行楼梯 */
    DNGN_SEALED_STAIRS_DOWN,            /**< 密封的下行楼梯 */
#if TAG_MAJOR_VERSION == 34
    DNGN_TRAP_ALARM,                    /**< 警报陷阱（旧版本兼容） */
    DNGN_TRAP_ZOT,                      /**< Zot 陷阱（旧版本兼容） */
    DNGN_PASSAGE_OF_GOLUBRIA,           /**< Golubria 通道（旧版本兼容） */
#endif

    DNGN_ENTER_ZIGGURAT,                /**< 进入 Ziggurat */
    DNGN_ENTER_BAZAAR,                  /**< 进入集市 */
    DNGN_ENTER_TROVE,                   /**< 进入宝库 */
#if TAG_MAJOR_VERSION > 34
    DNGN_ENTER_NECROPOLIS,              /**< 进入大墓地 */
#endif
    DNGN_ENTER_SEWER,                   /**< 进入下水道 */
    DNGN_ENTER_OSSUARY,                 /**< 进入骨库 */
    DNGN_ENTER_BAILEY,                  /**< 进入城堡 */
#if TAG_MAJOR_VERSION > 34
    DNGN_ENTER_GAUNTLET,                /**< 进入试炼场 */
#endif
    DNGN_ENTER_ICE_CAVE,                /**< 进入冰窟 */
    DNGN_ENTER_VOLCANO,                 /**< 进入火山 */
#if TAG_MAJOR_VERSION > 34
    DNGN_ENTER_GULCH,                   /**< 进入峡谷 */
#endif
    DNGN_ENTER_WIZLAB,                  /**< 进入巫师实验室 */
    DNGN_ENTER_DESOLATION,              /**< 进入荒芜之地 */
#if TAG_MAJOR_VERSION > 34
    DNGN_ENTER_ARENA,                   /**< 进入竞技场 */
    DNGN_ENTER_CRUCIBLE,                /**< 进入熔炉 */
#endif

    DNGN_EXIT_ZIGGURAT,                 /**< 离开 Ziggurat */
    DNGN_EXIT_BAZAAR,                   /**< 离开集市 */
    DNGN_EXIT_TROVE,                    /**< 离开宝库 */
#if TAG_MAJOR_VERSION > 34
    DNGN_EXIT_NECROPOLIS,               /**< 离开大墓地 */
#endif
    DNGN_EXIT_SEWER,                    /**< 离开下水道 */
    DNGN_EXIT_OSSUARY,                  /**< 离开骨库 */
    DNGN_EXIT_BAILEY,                   /**< 离开城堡 */
#if TAG_MAJOR_VERSION > 34
    DNGN_EXIT_GAUNTLET,                 /**< 离开试炼场 */
#endif
    DNGN_EXIT_ICE_CAVE,                 /**< 离开冰窟 */
    DNGN_EXIT_VOLCANO,                  /**< 离开火山 */
#if TAG_MAJOR_VERSION > 34
    DNGN_EXIT_GULCH,                    /**< 离开峡谷 */
#endif
    DNGN_EXIT_WIZLAB,                   /**< 离开巫师实验室 */
#if TAG_MAJOR_VERSION == 34
    DNGN_EXIT_LABYRINTH,                /**< 离开迷宫（旧版本兼容） */
#endif
    DNGN_EXIT_DESOLATION,               /**< 离开荒芜之地 */
#if TAG_MAJOR_VERSION > 34
    DNGN_EXIT_ARENA,                    /**< 离开竞技场 */
    DNGN_EXIT_CRUCIBLE,                 /**< 离开熔炉 */
#endif
#if TAG_MAJOR_VERSION == 34

    // 旧版本兼容：TAG_MAJOR_VERSION == 34 时的额外定义
    DNGN_ALTAR_GOZAG,                   /**< Gozag 神祇祭坛（旧版本兼容） */
    DNGN_ALTAR_QAZLAL,                  /**< Qazlal 神祇祭坛（旧版本兼容） */
    DNGN_ALTAR_RU,                      /**< Ru 神祇祭坛（旧版本兼容） */

    DNGN_TRAP_SHADOW,                   /**< 暗影陷阱（旧版本兼容） */
    DNGN_TRAP_SHADOW_DORMANT,           /**< 休眠暗影陷阱（旧版本兼容） */
    DNGN_ALTAR_ECUMENICAL,              /**< 普世祭坛（旧版本兼容） */
    DNGN_ALTAR_PAKELLAS,                /**< Pakellas 神祇祭坛（旧版本兼容） */
    DNGN_ALTAR_USKAYAW,                 /**< Uskayaw 神祇祭坛（旧版本兼容） */
    DNGN_ALTAR_HEPLIAKLQANA,            /**< Hepliaklqana 神祇祭坛（旧版本兼容） */

    DNGN_ENDLESS_SALT,                  /**< 无尽盐原（旧版本兼容） */
    DNGN_ALTAR_WU_JIAN,                 /**< Wu Jian 神祇祭坛（旧版本兼容） */
    DNGN_TRANSPORTER,                   /**< 传送器（旧版本兼容） */
    DNGN_TRANSPORTER_LANDING,           /**< 传送器着陆点（旧版本兼容） */
    DNGN_TRAP_DISPERSAL,                /**< 驱散陷阱（旧版本兼容） */
    DNGN_ENTER_GAUNTLET,                /**< 进入试炼场（旧版本兼容） */
    DNGN_EXIT_GAUNTLET,                 /**< 离开试炼场（旧版本兼容） */
    DNGN_CLOSED_CLEAR_DOOR,             /**< 关闭的透明门（旧版本兼容） */
    DNGN_OPEN_CLEAR_DOOR,               /**< 敞开的透明门（旧版本兼容） */
    DNGN_RUNED_CLEAR_DOOR,              /**< 符文封印的透明门（旧版本兼容） */
    DNGN_SEALED_CLEAR_DOOR,             /**< 密封的透明门（旧版本兼容） */
    DNGN_TOXIC_BOG,                     /**< 毒沼（旧版本兼容） */

    DNGN_TRAP_ARCHMAGE,                 /**< 大法师陷阱（旧版本兼容） */
    DNGN_TRAP_SPEAR,                    /**< 长矛陷阱（旧版本兼容） */
    DNGN_TRAP_TYRANT,                   /**< 暴君陷阱（旧版本兼容） */
    DNGN_TRAP_HARLEQUIN,                /**< 小丑陷阱（旧版本兼容） */
    DNGN_TRAP_BOLT,                     /**< 弩箭陷阱（旧版本兼容） */
    DNGN_TRAP_NET,                      /**< 网陷阱（旧版本兼容） */
    DNGN_TRAP_PLATE,                    /**< 压力板陷阱（旧版本兼容） */
    DNGN_TRAP_TELEPORT_PERMANENT,       /**< 永久传送陷阱（旧版本兼容） */
    DNGN_TRAVEL_TRAIL,                  /**< 行走路径（旧版本兼容） */

    DNGN_PETRIFIED_TREE,                /**< 石化树（旧版本兼容） */
    DNGN_MANGROVE,                      /**< 红树林（旧版本兼容） */
    DNGN_DEMONIC_TREE,                  /**< 恶魔树（旧版本兼容） */
    DNGN_ENTER_ARENA,                   /**< 进入竞技场（旧版本兼容） */
    DNGN_EXIT_ARENA,                    /**< 离开竞技场（旧版本兼容） */
    DNGN_ALTAR_IGNIS,                   /**< Ignis 神祇祭坛（旧版本兼容） */
    DNGN_BROKEN_DOOR,                   /**< 破损的门（旧版本兼容） */
    DNGN_BROKEN_CLEAR_DOOR,             /**< 破损的透明门（旧版本兼容） */
    DNGN_EXIT_DIS,                      /**< 离开 Dis（旧版本兼容） */
    DNGN_EXIT_GEHENNA,                  /**< 离开 Gehenna（旧版本兼容） */
    DNGN_EXIT_COCYTUS,                  /**< 离开 Cocytus（旧版本兼容） */
    DNGN_EXIT_TARTARUS,                 /**< 离开 Tartarus（旧版本兼容） */
    DNGN_RUNELIGHT,                     /**< 符文光芒（旧版本兼容） */
    DNGN_MUD,                           /**< 泥浆（旧版本兼容） */
    DNGN_BINDING_SIGIL,                 /**< 束缚印记（旧版本兼容） */
    DNGN_METAL_STATUE,                  /**< 金属雕像（旧版本兼容） */
    DNGN_CACHE_OF_FRUIT,                /**< 水果储藏（旧版本兼容） */
    DNGN_CACHE_OF_MEAT,                 /**< 肉类储藏（旧版本兼容） */
    DNGN_ORB_DAIS,                      /**< 能量球台座（旧版本兼容） */
    DNGN_ENTER_CRUCIBLE,                /**< 进入熔炉（旧版本兼容） */
    DNGN_EXIT_CRUCIBLE,                 /**< 离开熔炉（旧版本兼容） */
    DNGN_FOUNTAIN_EYES,                 /**< 眼睛喷泉（旧版本兼容） */
    DNGN_CACHE_OF_BAKED_GOODS,          /**< 烘焙食品储藏（旧版本兼容） */
    DNGN_DECORATIVE_FLOOR,              /**< 装饰地板（旧版本兼容） */
    DNGN_SPIKE_LAUNCHER,                /**< 尖刺发射器（旧版本兼容） */
    DNGN_TRAP_DEVOURER,                 /**< 吞噬者陷阱（旧版本兼容） */
    DNGN_ENTER_NECROPOLIS,              /**< 进入大墓地（旧版本兼容） */
    DNGN_EXIT_NECROPOLIS,               /**< 离开大墓地（旧版本兼容） */
    DNGN_FRIGID_WALL,                   /**< 寒冷墙壁（旧版本兼容） */
    DNGN_ZOT_STATUE,                    /**< Zot 雕像（旧版本兼容） */
    DNGN_TRAP_DISPERSAL_INACTIVE,       /**< 未激活的驱散陷阱（旧版本兼容） */
    DNGN_ENTER_GULCH,                   /**< 进入峡谷（旧版本兼容） */
    DNGN_EXIT_GULCH,                    /**< 离开峡谷（旧版本兼容） */
    DNGN_MOULD_PATCH,                   /**< 霉菌斑块（旧版本兼容） */
    DNGN_PURIFIED_MUTATION_CATALYST,    /**< 净化变异催化剂（旧版本兼容） */
#endif

    NUM_FEATURES                        /**< 地形类型总数 */
};
COMPILE_CHECK(NUM_FEATURES <= 256);
