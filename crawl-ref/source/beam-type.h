#pragma once

/**
 * @file beam-type.h
 * @brief DCSS 光束/投射物类型枚举定义
 * @details 定义游戏中所有光束（beam）和投射物效果的类型，包括：
 * - 元素伤害光束（火焰、冰霜、闪电、毒液等）
 * - 附魔效果光束（减速、加速、治疗、变形等）
 * - 特殊效果光束（传送、致盲、混乱等）
 */
enum beam_type                  // bolt::flavour
{
    BEAM_NONE,                        /**< 无光束 */

    BEAM_MISSILE,                     /**< 投射物 */
    BEAM_MMISSILE,                    /**< 魔法投射物（不可抗拒） */
    BEAM_FIRE,                        /**< 火焰 */
    BEAM_FIRST_RANDOM = BEAM_FIRE,
    BEAM_COLD,                        /**< 冰霜 */
    BEAM_MAGIC,                       /**< 魔法 */
    BEAM_ELECTRICITY,                 /**< 闪电 */
    BEAM_POISON,                      /**< 毒液 */
    BEAM_NEG,                         /**< 负能量 */
    BEAM_ACID,                        /**< 酸液 */
    BEAM_LAST_RANDOM = BEAM_ACID,
    BEAM_MIASMA,                      /**< 瘴气 */
    BEAM_WATER,                       /**< 水流 */

    BEAM_SPORE,                       /**< 孢子 */
    BEAM_POISON_ARROW,               /**< 毒箭 */
    BEAM_DAMNATION,                   /**< 诅咒 */
    BEAM_STICKY_FLAME,               /**< 黏性火焰 */
    BEAM_STEAM,                       /**< 蒸汽 */
    BEAM_ENERGY,                      /**< 能量 */
    BEAM_HOLY,                        /**< 神圣 */
    BEAM_FRAG,                        /**< 碎片 */
    BEAM_LAVA,                        /**< 熔岩 */
    BEAM_ICE,                         /**< 冰晶 */
    BEAM_THUNDER,                     /**< 雷霆 */
    BEAM_STUN_BOLT,                   /**< 眩晕弹 */
    BEAM_DESTRUCTION,                 /**< 毁灭 */
    BEAM_RANDOM,                      /**< 随机元素（火焰至酸液） */
    BEAM_CHAOS,                       /**< 混沌 */
    BEAM_UNRAVELLED_MAGIC,            /**< 解体魔法 */
    BEAM_LIGHT,                       /**< 光芒 */
    BEAM_DEVASTATION,                 /**< 毁坏 */
    BEAM_UMBRAL_TORCHLIGHT,           /**< 暗影火光 */
    BEAM_FOUL_FLAME,                  /**< 污秽之焰 */
    BEAM_CRYSTALLISING,               /**< 结晶化 */
    BEAM_WARPING,                     /**< 扭曲 */
    BEAM_QAZLAL,                      /**< 卡兹拉尔之力 */
    BEAM_HAEMOCLASM,                  /**< 血崩 */
    BEAM_BLOODRITE,                   /**< 血祭 */
    BEAM_SEISMIC,                     /**< 地震 */
    BEAM_BOLAS,                       /**< 套索 */
    BEAM_MERCURY,                     /**< 水银 */
    BEAM_BAT_CLOUD,                   /**< 蝙蝠云 */
    BEAM_ANTIMAGIC,                   /**< 反魔法 */

    // 附魔效果
    BEAM_SLOW,                        /**< 减速 */
    BEAM_FIRST_ENCHANTMENT = BEAM_SLOW,
    BEAM_HASTE,                       /**< 加速 */
    BEAM_MIGHT,                       /**< 强化 */
    BEAM_HEALING,                     /**< 治疗 */
    BEAM_PARALYSIS,                   /**< 麻痹 */
    BEAM_CONFUSION,                   /**< 混乱 */
    BEAM_INVISIBILITY,                /**< 隐形 */
    BEAM_DIGGING,                     /**< 挖掘 */
    BEAM_TELEPORT,                    /**< 传送 */
    BEAM_POLYMORPH,                   /**< 变形 */
    BEAM_MALMUTATE,                   /**< 恶性变异 */
    BEAM_CHARM,                       /**< 魅惑 */
    BEAM_BANISH,                      /**< 放逐 */
    BEAM_PAIN,                        /**< 痛苦 */
    BEAM_DISPEL_UNDEAD,               /**< 驱散亡灵 */
    BEAM_MINDBURST,                   /**< 精神爆发 */
    BEAM_BLINK,                       /**< 闪烁 */
    BEAM_BLINK_CLOSE,                 /**< 近距闪烁 */
    BEAM_BECKONING,                   /**< 召唤 */
    BEAM_PETRIFY,                     /**< 石化 */
    BEAM_CORONA,                      /**< 日冕 */
    BEAM_PORKALATOR,                  /**< 笨拙术 */
    BEAM_HIBERNATION,                 /**< 冬眠 */
    BEAM_BERSERK,                     /**< 狂暴 */
    BEAM_SLEEP,                       /**< 睡眠 */
    BEAM_INNER_FLAME,                 /**< 内心火焰 */
    BEAM_SENTINEL_MARK,               /**< 哨兵标记 */
    BEAM_DIMENSION_ANCHOR,            /**< 空间锚 */
    BEAM_VULNERABILITY,               /**< 易伤 */
    BEAM_MALIGN_OFFERING,             /**< 恶意祭品 */
    BEAM_VIRULENCE,                   /**< 病毒性 */
    BEAM_AGILITY,                     /**< 敏捷 */
    BEAM_SAP_MAGIC,                   /**< 汲取魔法 */
    BEAM_TUKIMAS_DANCE,               /**< 图基玛之舞 */
    BEAM_RESISTANCE,                  /**< 抗性 */
    BEAM_UNRAVELLING,                  /**< 瓦解 */
    BEAM_SHARED_PAIN,                 /**< 共享痛苦 */
    BEAM_IRRESISTIBLE_CONFUSION,      /**< 不可抗混乱 */
    BEAM_INFESTATION,                 /**< 侵扰 */
    BEAM_AGONY,                       /**< 剧痛 */
    BEAM_VILE_CLUTCH,                 /**< 邪恶之握 */
    BEAM_ROOTS,                       /**< 根须 */
    BEAM_VAMPIRIC_DRAINING,           /**< 吸血 */
    BEAM_CONCENTRATE_VENOM,           /**< 浓缩毒液 */
    BEAM_ENFEEBLE,                    /**< 虚弱 */
    BEAM_SOUL_SPLINTER,               /**< 灵魂碎片 */
    BEAM_VITRIFY,                     /**< 玻璃化 */
    BEAM_VITRIFYING_GAZE,             /**< 玻璃化凝视 */
    BEAM_WEAKNESS,                    /**< 虚弱 */
    BEAM_CURSE_OF_AGONY,              /**< 剧痛诅咒 */
    BEAM_RIMEBLIGHT,                  /**< 寒霜枯萎 */
    BEAM_SHADOW_TORPOR,               /**< 暗影迟钝 */
    BEAM_DOUBLE_VIGOUR,               /**< 双重活力 */
    BEAM_VEX,                         /**< 烦恼 */
    BEAM_ILL_OMEN,                    /**< 凶兆 */
    BEAM_WARP_BODY,                   /**< 扭曲身体 */
    BEAM_DIMINISH_SPELLS,             /**< 法术衰减 */
    BEAM_LAST_ENCHANTMENT = BEAM_DIMINISH_SPELLS,

    BEAM_MEPHITIC,                    /**< 臭气 */
    BEAM_AIR,                         /**< 空气 */
    BEAM_PETRIFYING_CLOUD,            /**< 石化云 */
    BEAM_ENSNARE,                     /**< 陷阱 */
    BEAM_DEATH_RATTLE,                /**< 死亡挣扎 */
    BEAM_LAST_REAL = BEAM_DEATH_RATTLE,

    // 用于获取光束的视觉效果
    BEAM_VISUAL,                      /**< 视觉效果 */

    BEAM_TORMENT_DAMAGE,              /**< 折磨伤害（伪光束） */
    BEAM_FIRST_PSEUDO = BEAM_TORMENT_DAMAGE,

    NUM_BEAMS
};
