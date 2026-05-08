#pragma once

#include "tag-version.h"

/**
 * @file branch-type.h
 * @brief DCSS 地牢分支类型枚举定义
 * @details 定义游戏中所有地牢分支（branch）的类型，包括：
 * - 主地牢层（Dungeon）
 * - 种族分支（Orc、Elf、Dwarf 等）
 * - 元素分支（Swamp、Slime、Shoals 等）
 * - 地狱分支（Dis、Gehenna、Cocytus、Tartarus）
 * - 特殊分支（Abyss、Pandemonium、Ziggurat 等）
 * - 商店/任务分支（Bazaar、Trove、Ossuary 等）
 */
enum branch_type                // you.where_are_you
{
    BRANCH_DUNGEON,                    /**< 主地牢 */
    BRANCH_TEMPLE,                     /**< 神殿 */
    BRANCH_FIRST_NON_DUNGEON = BRANCH_TEMPLE,
    BRANCH_ORC,                        /**< 兽人矿井 */
    BRANCH_ELF,                        /**< 精灵领地 */
#if TAG_MAJOR_VERSION == 34
    BRANCH_DWARF,                      /**< 矮人堡垒 */
#endif
    BRANCH_LAIR,                       /**< 怪物巢穴 */
    BRANCH_SWAMP,                      /**< 沼泽 */
    BRANCH_SHOALS,                     /**< 浅滩 */
    BRANCH_SNAKE,                      /**< 蛇穴 */
    BRANCH_SPIDER,                     /**< 蜘蛛巢穴 */
    BRANCH_SLIME,                      /**< 黏液位面 */
    BRANCH_VAULTS,                     /**< 金库 */
#if TAG_MAJOR_VERSION == 34
    BRANCH_BLADE,                      /**< 剑之圣所 */
#endif
    BRANCH_CRYPT,                      /**< 地下墓穴 */
    BRANCH_TOMB,                       /**< 陵墓 */
#if TAG_MAJOR_VERSION > 34
    BRANCH_DEPTHS,                     /**< 深渊 */
#endif
    BRANCH_VESTIBULE,                  /**< 前厅（地狱入口） */
    BRANCH_DIS,                        /**< 地狱第一层：Dis */
    BRANCH_GEHENNA,                    /**< 地狱第二层：Gehenna */
    BRANCH_COCYTUS,                   /**< 地狱第三层：Cocytus */
    BRANCH_TARTARUS,                   /**< 地狱第四层：Tartarus */
      BRANCH_FIRST_HELL = BRANCH_DIS,
      BRANCH_LAST_HELL = BRANCH_TARTARUS,
    BRANCH_ZOT,                        /**< Zot 领 */
#if TAG_MAJOR_VERSION == 34
    BRANCH_FOREST,                     /**< 森林 */
#endif
    BRANCH_ABYSS,                      /**< 深渊 */
    BRANCH_PANDEMONIUM,               /**< 混沌界 */
    BRANCH_ZIGGURAT,                   /**< 通天塔 */
#if TAG_MAJOR_VERSION == 34
    BRANCH_LABYRINTH,                  /**< 迷宫 */
#endif
#if TAG_MAJOR_VERSION > 34
    BRANCH_NECROPOLIS,                 /**< 亡灵城 */
#endif
    BRANCH_BAZAAR,                     /**< 集市（商店分支） */
    BRANCH_TROVE,                      /**< 宝库 */
    BRANCH_SEWER,                      /**< 下水道 */
    BRANCH_OSSUARY,                    /**< 骨灰堂 */
    BRANCH_BAILEY,                     /**< 外院 */
#if TAG_MAJOR_VERSION > 34
    BRANCH_GAUNTLET,                  /**< 挑战关卡 */
#endif
    BRANCH_ICE_CAVE,                   /**< 冰洞 */
    BRANCH_VOLCANO,                    /**< 火山 */
#if TAG_MAJOR_VERSION > 34
    BRANCH_GULCH,                     /**< 峡谷 */
#endif
    BRANCH_WIZLAB,                     /**< 巫师实验室 */
#if TAG_MAJOR_VERSION == 34
    BRANCH_DEPTHS,                     /**< 深渊 */
#endif
    BRANCH_DESOLATION,                 /**< 荒芜之地 */
#if TAG_MAJOR_VERSION == 34
    BRANCH_GAUNTLET,                  /**< 挑战关卡 */
#endif
    BRANCH_ARENA,                      /**< 竞技场 */
    BRANCH_CRUCIBLE,                   /**< 坩埚 */
#if TAG_MAJOR_VERSION == 34
    BRANCH_NECROPOLIS,                 /**< 亡灵城 */
    BRANCH_GULCH,                     /**< 峡谷 */
#endif
    NUM_BRANCHES,

    GLOBAL_BRANCH_INFO = 127,
};
