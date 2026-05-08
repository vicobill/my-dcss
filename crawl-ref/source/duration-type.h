#pragma once

#include "tag-version.h"

/**
 * @file duration-type.h
 * @brief 持续时间类型枚举定义
 * @details 定义游戏中各种状态效果的持续时间类型，包括增益法术、debuff、
 *          冷却时间等各种临时效果的计时器。每个枚举值对应一种状态效果，
 *          其持续时间由游戏引擎在运行时管理。
 */
enum duration_type
{
    DUR_INVIS,                /**< 隐形状态 */
    DUR_CONF,                 /**< 混乱状态 */
    DUR_PARALYSIS,            /**< 麻痹状态 */
    DUR_SLOW,                 /**< 缓慢状态 */
    DUR_MESMERISED,           /**< 被敌人催眠 */
    DUR_HASTE,                /**< 加速状态 */
    DUR_MIGHT,                /**< 强身状态 */
    DUR_BRILLIANCE,           /**< 聪慧状态 */
    DUR_AGILITY,              /**< 敏捷状态 */
    DUR_FLIGHT,               /**< 飞行状态 */
    DUR_BERSERK,              /**< 狂暴状态 */
    DUR_POISONING,            /**< 中毒状态 */

    DUR_CONFUSING_TOUCH,      /**< 困惑触摸法术 */
#if TAG_MAJOR_VERSION == 34
    DUR_SURE_BLADE,
#endif
    DUR_CORONA,               /**< 银光冠 */
    DUR_DEATHS_DOOR,          /**< 死亡之门 */

#if TAG_MAJOR_VERSION == 34
    DUR_FIRE_SHIELD,
    DUR_BUILDING_RAGE,
#endif
    DUR_EXHAUSTED,            /**< 狂暴后的疲劳 */

    DUR_STICKY_FLAME,         /**< 粘性火焰 */
    DUR_ICY_ARMOUR,           /**< 冰霜护甲 */
#if TAG_MAJOR_VERSION == 34
    DUR_REPEL_MISSILES,
    DUR_JELLY_PRAYER,
#endif
    DUR_PIETY_POOL,           /**< 虔诚度分配计时 */
    DUR_DIVINE_VIGOUR,        /**< 艾莉娅神圣活力持续时间 */
    DUR_DIVINE_STAMINA,       /**< 辛恩神圣体力持续时间 */
    DUR_DIVINE_SHIELD,        /**< 圣光神祇神圣护盾剩余次数 */
#if TAG_MAJOR_VERSION == 34
    DUR_REGENERATION,
#endif
    DUR_SWIFTNESS,            /**< 迅捷状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_CONTROLLED_FLIGHT,
#endif
    DUR_TELEPORT,             /**< 传送术 */
#if TAG_MAJOR_VERSION == 34
    DUR_CONTROL_TELEPORT,
#endif
    DUR_BREATH_WEAPON,        /**< 呼吸武器冷却 */
    DUR_TRANSFORMATION,       /**< 变形状态 */
    DUR_DEATH_CHANNEL,         /**< 死亡通灵 */
#if TAG_MAJOR_VERSION == 34
    DUR_DEFLECT_MISSILES,
    DUR_PHASE_SHIFT,
    DUR_SEE_INVISIBLE,
    DUR_EXCRUCIATING_WOUNDS,
#endif
    DUR_DEMONIC_GUARDIAN,      /**< 恶魔守卫超时 */
    DUR_POWERED_BY_DEATH,     /**< 死亡之力 */
    DUR_SILENCE,              /**< 沉默状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_CONDENSATION_SHIELD,
    DUR_MAGIC_ARMOUR,
    DUR_GOURMAND,
    DUR_BARGAIN,
    DUR_INSULATION,
#endif
    DUR_RESISTANCE,           /**< 抗性状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_SLAYING,
#endif
    DUR_STEALTH,              /**< 潜行状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_MAGIC_SHIELD,
#endif
    DUR_SLEEP,                /**< 睡眠状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_TELEPATHY,
#endif
    DUR_PETRIFIED,            /**< 石化状态 */
    DUR_LOWERED_WL,           /**< 智力降低 */
    DUR_REPEL_STAIRS_MOVE,    /**< 阻止上下楼梯（移动） */
    DUR_REPEL_STAIRS_CLIMB,   /**< 阻止上下楼梯（攀爬） */
    DUR_CLOUD_TRAIL,          /**< 云雾轨迹 */
    DUR_SLIMIFY,              /**< 粘液化 */
    DUR_TIME_STEP,            /**< 时间步进 */
    DUR_ICEMAIL_DEPLETED,     /**< 等待冰邮件恢复 */
#if TAG_MAJOR_VERSION == 34
    DUR_MISLED,
#endif
    DUR_QUAD_DAMAGE,          /**< 四倍伤害 */
    DUR_AFRAID,               /**< 恐惧状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_MIRROR_DAMAGE,
    DUR_SCRYING,
#endif
    DUR_VORTEX,               /**< 漩涡状态 */
    DUR_LIQUEFYING,           /**< 液化地面 */
    DUR_HEROISM,              /**< 英雄气概 */
    DUR_FINESSE,              /**< 精妙技巧 */
#if TAG_MAJOR_VERSION == 34
    DUR_LIFESAVING,
#endif
    DUR_STUN_IMMUNITY,        /**< 眩晕免疫 */
#if TAG_MAJOR_VERSION == 34
    DUR_DARKNESS,
#endif
    DUR_PETRIFYING,           /**< 正在石化 */
#if TAG_MAJOR_VERSION == 34
    DUR_SHROUD_OF_GOLUBRIA,
#endif
    DUR_VORTEX_COOLDOWN,      /**< 漩涡冷却 */
#if TAG_MAJOR_VERSION == 34
    DUR_NAUSEA,
#endif
    DUR_AMBROSIA,             /**< 神食效果 */
#if TAG_MAJOR_VERSION == 34
    DUR_TEMP_MUTATIONS,
#endif
    DUR_DISJUNCTION,          /**< 解除魔法 */
    DUR_VEHUMET_GIFT,         /**< 维乎梅特之礼 */
#if TAG_MAJOR_VERSION == 34
    DUR_BATTLESPHERE,
#endif
    DUR_SENTINEL_MARK,        /**< 哨兵标记 */
    DUR_SICKENING,            /**< 致病状态 */
    DUR_FLOODED,              /**< 淹没状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_WATER_HOLD_IMMUNITY,
#endif
    DUR_FLAYED,               /**< 剥皮状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_RETCHING,
#endif
    DUR_WEAK,                 /**< 虚弱状态 */
    DUR_DIMENSION_ANCHOR,     /**< 维度锚定 */
#if TAG_MAJOR_VERSION == 34
    DUR_ANTIMAGIC,
    DUR_SPIRIT_HOWL,
    DUR_INFUSION,
#endif
    DUR_FUGUE,                /**< 狂乱状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_SONG_OF_SHIELDING,
#endif
    DUR_TOXIC_RADIANCE,       /**< 毒性辐射 */
    DUR_RECITE,               /**< 诵经状态 */
    DUR_CONSTRICTED,          /**< 被勒紧 */
#if TAG_MAJOR_VERSION == 34
    DUR_SLEEP_IMMUNITY,
#endif
    DUR_FIRE_VULN,            /**< 易燃状态 */
    DUR_ELIXIR,               /**< 炼金术 */
#if TAG_MAJOR_VERSION == 34
    DUR_ELIXIR_MAGIC,
    DUR_ANTENNAE_EXTEND,
#endif
    DUR_TROGS_HAND,           /**< 托格之手的治疗 */
    DUR_BARBS,                /**< 倒刺状态 */
    DUR_POISON_VULN,          /**< 中毒易感 */
    DUR_FROZEN,               /**< 冰冻状态 */
    DUR_SAP_MAGIC,             /**< 吸取魔法 */
#if TAG_MAJOR_VERSION == 34
    DUR_MAGIC_SAPPED,
#endif
    DUR_DIMENSIONAL_BULLSEYE, /**< 维度靶心 */
    DUR_FORESTED,             /**< 森林化 */
    DUR_DRAGON_CALL,          /**< 巨龙召唤 */
    DUR_DRAGON_CALL_COOLDOWN, /**< 巨龙召唤冷却 */
#if TAG_MAJOR_VERSION == 34
    DUR_ABJURATION_AURA,
#endif
    DUR_MESMERISE_IMMUNE,     /**< 催眠免疫 */
    DUR_NO_POTIONS,           /**< 禁止使用药水 */
    DUR_QAZLAL_FIRE_RES,      /**< 卡兹拉防火 */
    DUR_QAZLAL_COLD_RES,      /**< 卡兹拉防寒 */
    DUR_QAZLAL_ELEC_RES,      /**< 卡兹拉防电 */
    DUR_QAZLAL_AC,            /**< 卡兹拉护甲加成 */
    DUR_CORROSION,            /**< 腐蚀状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_FORTITUDE,
#endif
    DUR_HORROR,               /**< 恐怖状态 */
    DUR_NO_SCROLLS,           /**< 禁止使用卷轴 */
#if TAG_MAJOR_VERSION == 34
    DUR_NEGATIVE_VULN,
#endif
    DUR_CLEAVE,               /**< 顺劈斩 */
    DUR_GOZAG_GOLD_AURA,      /**< 戈扎格金币光环 */
#if TAG_MAJOR_VERSION == 34
    DUR_COLLAPSE,
    DUR_BRAINLESS,
    DUR_CLUMSY,
    DUR_DEVICE_SURGE,
#endif
    DUR_OBLIVION_HOWL,        /**< 湮灭嚎叫 */
#if TAG_MAJOR_VERSION == 34
    DUR_OBLIVION_HOWL_IMMUNITY,
#endif
    DUR_VERTIGO,              /**< 眩晕状态 */
    DUR_ANCESTOR_DELAY,       /**< 祖先延迟 */
    DUR_SANGUINE_ARMOUR,      /**< 血之护甲 */
    DUR_NO_CAST,              /**< 禁止施法 */
    DUR_CHANNEL_ENERGY,        /**< 引导能量 */
    DUR_SPWPN_PROTECTION,     /**< 武器防护 */
    DUR_NO_HOP,               /**< 禁止跳跃 */
    DUR_HEAVENLY_STORM,       /**< 天界风暴 */
    DUR_DEATHS_DOOR_COOLDOWN, /**< 死亡之门冷却 */
    DUR_BERSERK_COOLDOWN,     /**< 狂暴冷却 */
    DUR_RECITE_COOLDOWN,      /**< 诵经冷却 */
    DUR_ACROBAT,              /**< 杂技状态 */
#if TAG_MAJOR_VERSION == 34
    DUR_SHAFT_IMMUNITY,
#endif
    DUR_NOXIOUS_BOG,          /**< 毒沼 */
    DUR_FROZEN_RAMPARTS,     /**< 冰冻壁垒 */
#if TAG_MAJOR_VERSION == 34
    DUR_STABBING,
#endif
    DUR_ATTRACTIVE,           /**< 吸引怪物 */
#if TAG_MAJOR_VERSION == 34
    DUR_LOCKED_DOWN,
#endif
    DUR_WORD_OF_CHAOS_COOLDOWN, /**< 混乱之语冷却 */
    DUR_SICKNESS,             /**< 疾病状态 */
    DUR_BLINKBOLT_COOLDOWN,   /**< 闪烁雷霆冷却 */
#if TAG_MAJOR_VERSION == 34
    DUR_DUEL_COMPLETE,
#endif
    DUR_RISING_FLAME,         /**< 升腾之焰 */
    DUR_BLINK_COOLDOWN,       /**< 闪烁冷却 */
    DUR_OOZEMANCY,            /**< 软泥法术 */
    DUR_FIERY_ARMOUR,         /**< 烈焰护甲 */
    DUR_ANIMATE_DEAD,        /**< 唤醒死灵 */
#if TAG_MAJOR_VERSION == 34
    DUR_CORPSE_ROT,
#endif
    DUR_NO_MOMENTUM,          /**< 无动能 */
    DUR_ENLIGHTENED,          /**< 觉醒状态 */
    DUR_REVELATION,           /**< 启示状态 */
    DUR_SIPHON_COOLDOWN,      /**< 虹吸冷却 */
    DUR_JINXBITE,             /**< 诅咒咬伤 */
#if TAG_MAJOR_VERSION == 34
    DUR_BINDING_SIGIL_WARNING,
#endif
    DUR_JINXBITE_LOST_INTEREST, /**< 诅咒目标失去兴趣 */
    DUR_VITRIFIED,            /**< 玻璃化 */
    DUR_STAMPEDE,             /**< 踩踏状态 */
    DUR_CANINE_FAMILIAR_DEAD, /**< 犬类仆从死亡 */
    DUR_TEMP_CLOUD_IMMUNITY,  /**< 临时云雾免疫 */
#if TAG_MAJOR_VERSION == 34
    DUR_VILE_CLUTCH_OLD,
#endif
    DUR_ALLY_RESET_TIMER,     /**< 盟友重置计时器 */
    DUR_BEOGH_DIVINE_CHALLENGE, /**< 比奥格神圣挑战 */
    DUR_BEOGH_CAN_RECRUIT,    /**< 比奥格可招募计时 */
    DUR_BEOGH_SEEKING_VENGEANCE, /**< 比奥格复仇计时 */
    DUR_BLOOD_FOR_BLOOD,      /**< 血债血偿 */
    DUR_FATHOMLESS_SHACKLES, /**< 无底镣铐 */
    DUR_CONSTRICTION_IMMUNITY, /**< 勒紧免疫 */
    DUR_GAVOTTE_COOLDOWN,     /**< 加沃特舞冷却 */
    DUR_FUSILLADE,            /**< 齐射状态 */
    DUR_PRIMORDIAL_NIGHTFALL, /**< 原始黄昏 */
    DUR_BLIND,                /**< 失明状态 */
    DUR_SIGN_OF_RUIN,         /**< 毁灭印记 */
    DUR_GRAVE_CLAW_RECHARGE,  /**< 墓穴之爪充能 */
    DUR_INFERNAL_LEGION,      /**< 地狱军团 */
    DUR_CELEBRANT_COOLDOWN,   /**< 赞美者冷却 */
    DUR_EXECUTION,            /**< 处决状态 */
    DUR_GROWING_DESTRUCTION,  /**< 增长破坏 */
    DUR_EPHEMERAL_SHIELD,     /**< 短暂护盾 */
    DUR_TIME_WARPED_BLOOD_COOLDOWN, /**< 时间扭曲血液冷却 */
#if TAG_MAJOR_VERSION == 34
    DUR_SPIKE_LAUNCHER_ACTIVE,
#endif
    DUR_PARAGON_ACTIVE,       /**< 典范激活 */
    DUR_FORTRESS_BLAST_TIMER, /**< 堡垒爆炸计时 */
    DUR_PHALANX_BARRIER,      /**< 方阵屏障 */
    DUR_BLINKITIS,            /**< 闪烁症 */
    DUR_VAINGLORY,            /**< 虚荣状态 */
    DUR_VEXED,                /**< 烦恼状态 */
    DUR_TRICKSTER_GRACE,      /**< 欺诈者优雅 */
    DUR_CACOPHONY,            /**< 刺耳噪音 */
    DUR_DROWSY,               /**< 困倦状态 */
    DUR_ENKINDLED,            /**< 点燃状态 */
    DUR_SHROUD_TIMEOUT,       /**< 裹尸布超时 */
    DUR_DETONATION_CATALYST,  /**< 催化爆炸 */
    DUR_RIME_YAK_AURA,        /**< 霜牦牛光环 */
    DUR_AUTODODGE,            /**< 自动闪避 */
    DUR_HIVE_COOLDOWN,        /**< 蜂巢冷却 */
    DUR_WEREFURY,             /**< 狼人狂怒 */
    DUR_MEDUSA_COOLDOWN,      /**< 美杜莎冷却 */
    DUR_DIMINISHED_SPELLS,    /**< 削弱法术 */
    DUR_DAZED,                /**< 晕眩状态 */
    DUR_PARRYING,             /**< 格挡状态 */
    DUR_STARDUST_COOLDOWN,    /**< 星尘冷却 */
    DUR_MESMERISM_COOLDOWN,   /**< 催眠冷却 */
    DUR_SPITEFUL_BLOOD_COOLDOWN, /**< 恶意之血冷却 */
    DUR_FLOODED_IMMUNITY,     /**< 淹没免疫 */
    DUR_DEVIOUS,              /**< 狡猾状态 */
    DUR_SLIMIFYING,           /**< 粘液化（进行中） */
    DUR_OOZE_REGEN,           /**< 软泥再生 */
    DUR_HELLFIRE_MORTAR_COOLDOWN, /**< 地狱火迫击炮冷却 */
    DUR_ENGORGED,             /**< 饱食状态 */
    DUR_EELJOLT_COOLDOWN,     /**< 鳗鱼电击冷却 */
    DUR_INDOMITABLE,          /**< 不屈状态 */
    DUR_SALVO,                /**< 齐射状态 */
    DUR_TAILWIND,             /**< 顺风状态 */
    NUM_DURATIONS             /**< 持续时间类型总数 */
};
