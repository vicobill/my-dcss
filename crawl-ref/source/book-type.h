#pragma once

#include "tag-version.h"

/**
 * @file book-type.h
 * @brief DCSS 魔法书类型枚举定义
 * @details 定义游戏中所有可用的魔法书类型，包括基础魔法书、主题魔法书、
 * 随机魔法书以及技能手册等。
 */
enum book_type
{
    BOOK_MINOR_MAGIC,                    /**< 初级魔法 */
    BOOK_CONJURATIONS,                   /**< 咒法书 */
    BOOK_FLAMES,                         /**< 烈焰之书 */
    BOOK_FROST,                          /**< 寒冰之书 */
    BOOK_WILDERNESS,                     /**< 荒野之书 */
    BOOK_FIRE,                           /**< 火焰之书 */
    BOOK_ICE,                            /**< 冰霜之书 */
    BOOK_SPATIAL_TRANSLOCATIONS,         /**< 空间位移之书 */
    BOOK_HEXES,                           /**< 咒术之书 */
    BOOK_YOUNG_POISONERS,                /**< 年轻毒师之书 */
    BOOK_LIGHTNING,                      /**< 闪电之书 */
    BOOK_DEATH,                          /**< 死亡之书 */
    BOOK_MISFORTUNE,                     /**< 厄运之书 */
    BOOK_SPONTANEOUS_COMBUSTION,         /**< 自燃之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_TRANSFIGURATIONS,               /**< 变形之书 */
#endif
    BOOK_FEN,                           /**< 沼泽之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_WAR_CHANTS = BOOK_FEN,         /**< 战歌（等于沼泽之书） */
#endif
    BOOK_SWAMP_SOJOURN,                  /**< 沼泽之旅 */
    BOOK_NECROMANCY,                     /**< 亡灵法术书 */
    BOOK_CALLINGS,                        /**< 召唤之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_MALEDICT,                       /**< 诅咒之书 */
#endif
    BOOK_AIR,                            /**< 空气之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_SKY,                           /**< 天空之书 */
#endif
    BOOK_WARP,                          /**< 扭曲之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_ENVENOMATIONS,                  /**< 淬毒之书 */
#endif
    BOOK_UNLIFE,                        /**< 亡者之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_CONTROL,                        /**< 控制之书 */
#endif
    BOOK_BATTLE,                         /**< 战斗之书 */
    BOOK_GEOMANCY,                       /**< 地理术之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_STONE,                         /**< 岩石之书 */
    BOOK_WIZARDRY,                      /**< 巫术之书 */
#endif
    BOOK_POWER,                          /**< 力量之书 */
    BOOK_CANTRIPS,                       /**< 小法术书 */
    BOOK_PARTY_TRICKS,                   /**< 戏法之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_AKASHIC_RECORD,                /**< 阿卡夏记录 */
#endif
    BOOK_DEBILITATION,                   /**< 虚弱之书 */
    BOOK_DRAGON,                         /**< 龙之书 */
    BOOK_BURGLARY,                       /**< 盗窃之书 */
    BOOK_DREAMS,                         /**< 梦境之书 */
    BOOK_TRANSMUTATION,                  /**< 变化之书 */
    BOOK_BEASTS,                         /**< 野兽之书 */

    BOOK_ANNIHILATIONS,                  /**< 湮灭之书 */
    BOOK_GRAND_GRIMOIRE,                /**< 大法典 */
    BOOK_NECRONOMICON,                  /**< 死灵之书 */

    MAX_FIXED_BOOK = BOOK_NECRONOMICON,

    BOOK_RANDART_LEVEL,                  /**< 随机固定魔法书（按等级生成） */
    BOOK_RANDART_THEME,                 /**< 随机主题魔法书 */

    BOOK_MANUAL,                         /**< 技能手册 */
#if TAG_MAJOR_VERSION == 34
    BOOK_BUGGY_DESTRUCTION,             /**< 缺陷毁灭之书 */
#endif

    BOOK_SPECTACLE,                      /**< 奇观之书 */
    BOOK_WINTER,                         /**< 寒冬之书 */
    BOOK_SPHERES,                        /**< 球体之书 */
    BOOK_ARMAMENTS,                      /**< 军备之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_PAIN,                          /**< 痛苦之书 */
#endif
    BOOK_DECAY,                          /**< 衰败之书 */
    BOOK_DISPLACEMENT,                   /**< 位移之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_RIME,                          /**< 寒霜之书 */
#endif
    BOOK_EVERBURNING,                    /**< 永恒燃烧之书 */
    BOOK_EARTH,                          /**< 大地之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_OZOCUBU,                       /**< 奥佐库布之书 */
#endif
    BOOK_SENSES,                         /**< 感知之书 */
    BOOK_MOON,                           /**< 月亮之书 */
    BOOK_BLASTING,                       /**< 爆裂之书 */
    BOOK_IRON,                           /**< 铁器之书 */
#if TAG_MAJOR_VERSION == 34
    BOOK_NEARBY,                        /**< 附近之书 */
#endif
    BOOK_TUNDRA,                         /**< 冻土之书 */
    BOOK_STORMS,                         /**< 风暴之书 */
    BOOK_WEAPONS,                        /**< 武器之书 */
    BOOK_SLOTH,                          /**< 怠惰之书 */
    BOOK_BLOOD,                          /**< 鲜血之书 */
    BOOK_THERE_AND_BACK,                /**< 往返之书 */
    BOOK_DANGEROUS_FRIENDS,              /**< 危险伙伴之书 */
    BOOK_TOUCH,                          /**< 接触之书 */
    BOOK_CHAOS,                          /**< 混沌之书 */
    BOOK_UNRESTRAINED,                  /**< 无拘束之书 */
    BOOK_BIOGRAPHIES_II,                /**< 传记 II */
    BOOK_BIOGRAPHIES_VII,               /**< 传记 VII */
    BOOK_TRISMEGISTUS,                   /**< 三重伟大之书 */
    BOOK_HUNTER,                         /**< 猎人指南 */
    BOOK_SCORCHING,                      /**< 焦灼之书 */
    BOOK_MAXWELL,                        /**< 麦克斯韦之书 */
    BOOK_MOVEMENT,                       /**< 移动之书 */
    BOOK_WICKED_CREATION,               /**< 邪恶造物之书 */
    BOOK_SIEGECRAFT,                     /**< 攻城术之书 */
    BOOK_MALADIES,                       /**< 疾病之书 */
    BOOK_CONDUCTIVITY,                   /**< 导电之书 */
    BOOK_CONSTRUCTION,                   /**< 建造之书 */
    BOOK_FORTRESS,                       /**< 堡垒之书 */
    BOOK_TRAPS,                          /**< 陷阱之书 */
    BOOK_CRYOFORMATION,                 /**< 冰晶形成之书 */
    BOOK_GRAVE,                          /**< 坟墓之书 */
    BOOK_METALWORKING,                  /**< 金属加工之书 */
    BOOK_DUALITY,                        /**< 二元之书 */
    BOOK_CONTRAPTIONS,                   /**< 精巧装置之书 */
    BOOK_PARCHMENT,                      /**< 羊皮纸之书 */
    NUM_BOOKS
};

#define NUM_FIXED_BOOKS      (MAX_FIXED_BOOK + 1)
