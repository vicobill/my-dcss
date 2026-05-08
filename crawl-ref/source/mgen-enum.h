/** @file mgen-enum.h
 * @brief 怪物生成相关枚举
 * @details 定义怪物生成系统使用的枚举类型，包括怪物群体类型（band_type）、
 *          生成接近度（proximity_type）和生成标志（mgen_flag）。
 */

#pragma once

#include "enum.h"

/** 怪物群体类型
 * @details 表示怪物可能以群体形式生成的各种类型组合。
 *          每个 BAND_* 值定义了一组怪物角色及其在生成时的配置。
 *          用于 enhancing monster generation variety.
 */
enum band_type
{
    BAND_NO_BAND                = 0,    /**< 无群体：单独生成 */
    BAND_KOBOLDS,                       /**< 狗头人群 */
    BAND_ORCS,                          /**< 兽人群 */
    BAND_ORC_WARRIOR,                   /**< 兽人战士群 */
    BAND_ORC_KNIGHT,                    /**< 兽人骑士群 */
    BAND_ORC_WARLORD,                   /**< 兽人 warlord 群 */
    BAND_KILLER_BEES,                   /**< 杀人蜂群 */
    BAND_CAUSTIC_SHRIKE,                /**< 腐蚀伯劳鸟群 */
    BAND_SHARD_SHRIKE,                  /**< 碎片伯劳鸟群 */
    BAND_LAUGHING_SKULLS,               /**< 笑颅飞头群 */
    BAND_SLIME_CREATURES,               /**< 史莱姆群 */
    BAND_YAKS,                          /**< 氂牛群 */
    BAND_UGLY_THINGS,                   /**< 丑怪群 */
    BAND_VERY_UGLY_THINGS,              /**< 极丑怪群 */
    BAND_HELL_HOUNDS,                   /**< 地狱猎犬群 */
    BAND_JACKALS,                       /**< 豺狼群 */
    BAND_HELL_KNIGHTS,                  /**< 地狱骑士群 */
    BAND_GNOLLS,                        /**< 豺狼人群 */
    BAND_WIGHTS,                        /**< 尸妖群 */
    BAND_CENTAURS,                      /**< 半人马群 */
    BAND_CENTAUR_WARRIORS,              /**< 半人马战士群 */
    BAND_YAKTAURS,                      /**< 氂牛人马群 */
    BAND_OGRES,                         /**< 食人魔群 */
    BAND_OGRE_MAGE,                     /**< 食人魔法师群 */
    BAND_OGRE_MAGE_EXTERN,              /**< 外部食人魔法师群 */
    BAND_DEATH_YAKS,                    /**< 死亡氂牛群 */
    BAND_NECROMANCER,                   /**< 死灵法师群 */
    BAND_BALRUG,                        /**< 巴洛炎魔群 */
    BAND_CACODEMON,                     /**< 恶鬼群 */
    BAND_EXECUTIONER,                   /**< 处刑者群 */
    BAND_HELLWING,                      /**< 地狱之翼群 */
    BAND_DEEP_ELF_KNIGHT,               /**< 高等精灵骑士群 */
    BAND_DEEP_ELF_HIGH_PRIEST,          /**< 高等精灵高级祭司群 */
    BAND_KOBOLD_DEMONOLOGIST,           /**< 狗头人恶魔学家群 */
    BAND_NAGAS,                         /**< 蛇人群 */
    BAND_GUARDIAN_SERPENT,              /**< 守护蛇群 */
    BAND_WOLVES,                        /**< 狼群 */
    BAND_GREEN_RATS,                    /**< 绿鼠群 */
    BAND_HELL_RATS,                     /**< 地狱鼠群 */
    BAND_DREAM_SHEEP,                   /**< 梦魇羊群 */
    BAND_GHOULS,                        /**< 食尸鬼群 */
    BAND_PRESERVER,                     /**< 保存者群 */
    BAND_DEEP_TROLL_SHAMAN,             /**< 深层巨魔萨满群 */
    BAND_HOGS,                          /**< 野猪群 */
    BAND_HELL_HOGS,                     /**< 地狱野猪群 */
    BAND_VAMPIRE_MOSQUITOES,            /**< 吸血鬼蚊群 */
    BAND_FIRE_BATS,                     /**< 火焰蝙蝠群 */
    BAND_BOGGARTS,                      /**< 博加特群 */
    BAND_BLINK_FROGS,                   /**< 闪现蛙群 */
    BAND_SKELETAL_WARRIORS,             /**< 骷髅战士群 */
    BAND_DRACONIAN,                     /**< 龙裔群 */
    BAND_PANDEMONIUM_LORD,              /**< 万魔殿领主群 */
    BAND_HARPIES,                       /**< 鸟妖群 */
    BAND_ILSUIW,                        /**< 伊尔苏伊丝（独特怪物） */
    BAND_AZRAEL,                        /**< 阿兹拉尔（独特怪物） */
    BAND_DUVESSA,                       /**< 杜薇莎（独特怪物） */
    BAND_KHUFU,                         /**< 库夫（独特怪物） */
    BAND_GOLDEN_EYE,                    /**< 金眼怪群 */
    BAND_PIKEL,                         /**< 派克尔（独特怪物） */
    BAND_MERFOLK_AQUAMANCER,            /**< 人鱼控水师群 */
    BAND_MERFOLK_IMPALER,               /**< 人鱼穿刺者群 */
    BAND_MERFOLK_JAVELINEER,            /**< 人鱼标枪手群 */
    BAND_ALLIGATOR,                     /**< 短吻鳄群 */
    BAND_ELEPHANT,                      /**< 象群 */
    BAND_REDBACK,                       /**< 红背蜘蛛群 */
    BAND_JUMPING_SPIDER,                /**< 跳蛛群 */
    BAND_TARANTELLA,                    /**< 塔兰泰拉蜘蛛群 */
    BAND_POLYPHEMUS,                    /**< 波吕斐摩斯（独特怪物） */
    BAND_VAULT_WARDEN,                  /**< 宝库守卫群 */
    BAND_DEATH_KNIGHT_STANDARD,         /**< 死亡骑士标准群 */
    BAND_JIANGSHI,                      /**< 僵尸群 */
    BAND_FAUNS,                         /**< 牧神群 */
    BAND_TENGU,                         /**< 天狗群 */
    BAND_SOJOBO,                        /**< 苏乔博（独特怪物） */
    BAND_SPRIGGANS,                     /**< 妖精群 */
    BAND_SPRIGGAN_ELITES,               /**< 妖精精英群 */
    BAND_ENCHANTRESS,                   /**< 女巫群 */
    BAND_SPRIGGAN_DRUID,                /**< 妖精德鲁伊群 */
    BAND_SPRIGGAN_RIDERS,               /**< 妖精骑手群 */
    BAND_PHANTASMAL_WARRIORS,           /**< 幻影战士群 */
    BAND_THRASHING_HORRORS,             /**< 恐怖鞭打者群 */
    BAND_RAIJU,                         /**< 雷兽群 */
    BAND_FAUN_PARTY,                    /**< 牧神派对群 */
    BAND_NAGA_RITUALIST,                /**< 蛇人仪式师群 */
    BAND_NAGA_SHARPSHOOTER,             /**< 蛇人狙击手群 */
    BAND_SALAMANDERS,                   /**< 火蜥蜴群 */
    BAND_SALAMANDER_ELITES,             /**< 火蜥蜴精英群 */
    BAND_BLOOD_SAINT,                   /**< 血之圣徒群 */
    BAND_WARMONGER,                     /**< 战争贩子群 */
    BAND_CORRUPTER,                     /**< 腐化者群 */
    BAND_SOUL_SCHOLAR,                  /**< 灵魂学者群 */
    BAND_VASHNIA,                       /**< 瓦什尼亚（独特怪物） */
    BAND_CEREBOV,                       /**< 塞雷波夫（独特怪物） */
    BAND_GLOORX_VLOQ,                   /**< 格洛克斯·弗洛克（独特怪物） */
    BAND_LOM_LOBON,                     /**< 洛姆·洛本（独特怪物） */
    BAND_MNOLEG,                        /**< 姆诺莱格（独特怪物） */
    BAND_DEATH_SCARABS,                 /**< 死亡圣甲虫群 */
    BAND_HOLIES,                        /**< 圣者群 */
    BAND_ROBIN,                         /**< 罗宾（独特怪物） */
    BAND_SPARK_WASPS,                   /**< 火花黄蜂群 */
    BAND_RANDOM_SINGLE,                 /**< 随机单一怪物 */
    BAND_JOSEPHINE,                     /**< 约瑟芬（独特怪物） */
    BAND_HOWLER_MONKEY,                 /**< 吼猴群 */
    BAND_MELIAI,                        /**< 梅利亚伊（独特怪物） */
    BAND_IRON_GOLEMS,                   /**< 铁魔像群 */
    BAND_SALTLINGS,                     /**< 盐晶怪群 */
    BAND_DANCING_WEAPONS,               /**< 舞动武器群 */
    BAND_MOLTEN_GARGOYLES,              /**< 熔岩石像鬼群 */
    BAND_GOLEMS,                        /**< 魔像群 */
    BAND_LINDWURMS,                     /**< 林德虫群 */
    BAND_DIRE_ELEPHANTS,                /**< 凶暴象群 */
    BAND_SIMULACRA,                     /**< 拟像群 */
    BAND_SPECTRALS,                     /**< 幽灵群 */
    BAND_MIXED_SPIDERS,                 /**< 混合蜘蛛群 */
    BAND_ORANGE_DEMONS,                 /**< 橙色恶魔群 */
    BAND_OBLIVION_HOUNDS,               /**< 湮灭猎犬群 */
    BAND_JELLYFISH,                     /**< 水母群 */
    BAND_SKYSHARKS,                     /**< 天鲨群 */
    BAND_UFETUBI,                       /**< 乌费图比（独特怪物） */
    BAND_BLASTMINER,                    /**< 爆破矿工群 */
    BAND_BRAIN_WORMS,                   /**< 脑虫群 */
    BAND_PROTEAN_PROGENITORS,           /**< 变形始祖群 */
    BAND_MARGERY,                       /**< 玛格丽（独特怪物） */
    BAND_LATE_ROKA,                     /**< 晚期的罗卡（独特怪物） */
    BAND_WEEPING_SKULLS,                /**< 哭泣头骨群 */
    BAND_THERMIC_DYNAMOS,               /**< 热力动能机群 */
    BAND_ORB_SPIDERS,                   /**< 宝珠蜘蛛群 */
    BAND_SIN_BEASTS,                    /**< 罪孽之兽群 */
    BAND_WURMS_AND_MASTER,              /**< 巨虫与虫师 */
    BAND_SLIMES_AND_MASTER,             /**< 史莱姆与史莱姆师 */
    BAND_ELEPHANTS_AND_MASTER,          /**< 象与驭象者 */
    BAND_SPHINXES,                      /**< 斯芬克斯群 */
    BAND_IRONBOUND_MECHANISTS,          /**< 铁板机械师群 */
    BAND_CAGES,                         /**< 囚笼群 */
    BAND_CHONCHON,                      /**< 琼琼（独特怪物） */
    BAND_FLESHCRAFT,                    /**< 血肉工艺群 */
    BAND_DEATH_KNIGHT_DRAUGR,           /**< 死亡骑士-德拉格群 */
    BAND_MIXED_WRAITHS,                 /**< 混合怨灵群 */
    BAND_BES_KEMWAR,                    /**< 贝斯·凯姆瓦（独特怪物） */
    BAND_ROCK_FISH,                     /**< 岩鱼群 */
    BAND_UNDERTAKERS,                   /**< 殡仪者群 */
    BAND_AMOEBA_ORGANS,                 /**< 变形虫器官群 */
    BAND_DRAINING_EYE_CORPS,            /**< 吸能眼军团群 */
    BAND_MORPHOGENIC_OOZE,              /**< 形态生成软泥群 */
    BAND_SEWAGE_SOVEREIGNS,             /**< 污水君主群 */
    NUM_BANDS                           /**< 群体类型总数（始终放在最后） */
};

/** 生成接近度类型
 * @details 表示怪物可生成位置相对于玩家的约束条件。
 */
enum proximity_type   // proximity to player to create monster
{
    PROX_ANYWHERE,              /**< 任意位置均可生成 */
    PROX_CLOSE_TO_PLAYER,       /**< 必须在玩家附近生成 */
    PROX_AWAY_FROM_PLAYER,      /**< 必须远离玩家生成 */
    PROX_AWAY_FROM_STAIRS,      /**< < 必须远离楼梯生成 */
    PROX_AWAY_FROM_ENTRANCE,    /**< 必须远离入口生成 */
};

/** 怪物生成标志
 * @details 控制怪物生成行为的标志位，可组合使用以指定生成约束。
 */
enum mgen_flag
{
    MG_NONE         = 0x000,
    MG_PERMIT_BANDS = 0x001, ///< allow placing band members too
    MG_FORCE_PLACE  = 0x002,
    MG_FORCE_BEH    = 0x004,
    MG_AUTOFOE      = 0x008, ///< will automatically choose in-sight foe (if friendly)
    MG_PATROLLING   = 0x010,
    MG_BAND_MINION  = 0x020,
    MG_DONT_COME    = 0x040, ///< suppress the "comes into view" spam
                   // 0x080, ///< was MG_DONT_CAP
    MG_FORBID_BANDS = 0x100, ///< override MG_PERMIT_BANDS
    MG_NO_OOD       = 0x200, ///< don't choose out-of-depth random monsters
    MG_PREFER_LAND  = 0x400, ///< don't place monsters in deep water / lava if
                             ///  they could be placed on land / shallow water
                             ///  instead.
    MG_SEE_SUMMONER = 0x800, ///< will always be generated in sight of its
                             ///  summoner
    MG_COPY_PARENT  = 0x1000, ///< if the summoner is summoned or charmed, will
                              ///  take on those properties themselves
};
DEF_BITFIELD(mgen_flags, mgen_flag);
