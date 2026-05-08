#pragma once

#include "tag-version.h"

/**
 * @file enchant-type.h
 * @brief 附魔类型枚举定义
 * @details 定义游戏中怪物和玩家身上的各种附魔/状态效果类型。
 *          这些附魔效果包括增益（如加速、隐形）、减益（如中毒、缓慢）、
 *          特殊状态（如召唤、变形）等。附魔列表需与mon-ench.cc中的
 *          enchant_names数组保持一致。
 */
// This list must match the enchant_names array in mon-ench.cc
// Enchantments that imply other enchantments should come first
// to avoid timeout message confusion. Currently:
//     berserk -> haste, might; fatigue -> slow
enum enchant_type
{
    ENCH_NONE = 0,            /**< 无附魔效果 */
    ENCH_BERSERK,              /**< 狂暴状态 */
    ENCH_HASTE,                /**< 加速状态 */
    ENCH_MIGHT,                /**< 强身状态 */
    ENCH_FATIGUE,              /**< 狂暴后的疲劳 */
    ENCH_SLOW,                 /**< 缓慢状态 */
    ENCH_FEAR,                 /**< 恐惧状态 */
    ENCH_CONFUSION,            /**< 混乱状态 */
    ENCH_INVIS,                /**< 隐形状态 */
    ENCH_POISON,               /**< 中毒状态 */
#if TAG_MAJOR_VERSION == 34
    ENCH_ROT,
#endif
    ENCH_SUMMON,               /**< 召唤状态 */
    ENCH_SUMMON_TIMER,         /**< 召唤计时器 */
    ENCH_CORONA,               /**< 光冠效果 */
    ENCH_CHARM,                /**< 魅惑状态 */
    ENCH_STICKY_FLAME,         /**< 粘性火焰 */
    ENCH_GLOWING_SHAPESHIFTER, /**< 发光变形怪 */
    ENCH_SHAPESHIFTER,         /**< 变形状态 */
    ENCH_TP,                   /**< 瞬移状态 */
    ENCH_SLEEP_WARY,           /**< 警惕睡眠 */
#if TAG_MAJOR_VERSION == 34
    ENCH_SUBMERGED,
    ENCH_SHORT_LIVED,
#endif
    ENCH_PARALYSIS,            /**< 麻痹状态 */
    ENCH_SICK,                 /**< 生病状态 */
#if TAG_MAJOR_VERSION == 34
    ENCH_SLEEPY,               /**< 困倦状态（怪物在此状态下无法醒来） */
#endif
    ENCH_HELD,                 /**< 被网困住 */
#if TAG_MAJOR_VERSION == 34
    ENCH_OLD_BATTLE_FRENZY,
    ENCH_TEMP_PACIF,
#endif
    ENCH_PETRIFYING,           /**< 正在石化 */
    ENCH_PETRIFIED,            /**< 已石化 */
    ENCH_LOWERED_WL,           /**< 智力降低 */
    ENCH_SOUL_RIPE,            /**< 灵魂成熟 */
    ENCH_SLOWLY_DYING,         /**< 缓慢死亡 */
#if TAG_MAJOR_VERSION == 34
    ENCH_EAT_ITEMS,
#endif
    ENCH_AQUATIC_LAND,         /**< 水生生物在陆地上（会持续掉血） */
#if TAG_MAJOR_VERSION == 34
    ENCH_SPORE_PRODUCTION,
    ENCH_SLOUCH,
#endif
    ENCH_SWIFT,                /**< 疾速状态 */
    ENCH_TIDE,                 /**< 潮汐效果 */
    ENCH_FRENZIED,             /**< 疯狂（狂暴+改变态度） */
    ENCH_SILENCE,              /**< 沉默状态 */
    ENCH_AWAKEN_FOREST,         /**< 唤醒森林 */
    ENCH_EXPLODING,             /**< 爆炸状态 */
#if TAG_MAJOR_VERSION == 34
    ENCH_BLEED,
    ENCH_PORTAL_TIMER,
#endif
    ENCH_SEVERED,              /**< 切断状态 */
    ENCH_ANTIMAGIC,            /**< 反魔法 */
#if TAG_MAJOR_VERSION == 34
    ENCH_FADING_AWAY,
    ENCH_PREPARING_RESURRECT,
#endif
    ENCH_REGENERATION,         /**< 再生状态 */
    ENCH_STRONG_WILLED,        /**< 意志坚定 */
    ENCH_MIRROR_DAMAGE,        /**< 镜影伤害 */
#if TAG_MAJOR_VERSION == 34
    ENCH_MAGIC_ARMOUR,
    ENCH_FEAR_INSPIRING,
#endif
    ENCH_PORTAL_PACIFIED,      /**< 传送门已和平化 */
#if TAG_MAJOR_VERSION == 34
    ENCH_WITHDRAWN,
    ENCH_ATTACHED,
    ENCH_LIFE_TIMER,           /**< 恶魔守卫最短存在时间 */
#endif
    ENCH_FLIGHT,               /**< 飞行状态 */
    ENCH_LIQUEFYING,           /**< 液化地面 */
    ENCH_POLAR_VORTEX,         /**< 极地漩涡 */
#if TAG_MAJOR_VERSION == 34
    ENCH_FAKE_ABJURATION,
#endif
    ENCH_DAZED,                /**< 晕眩（受到伤害前无法行动） */
    ENCH_MUTE,                 /**< 沉默 */
    ENCH_BLIND,                 /**< 失明（一切都是隐形的） */
    ENCH_DUMB,                 /**< 迟钝（另一种麻痹） */
    ENCH_MAD,                   /**< 疯狂（另一种混乱） */
    ENCH_SILVER_CORONA,         /**< 辛的银光 */
    ENCH_RECITE_TIMER,          /**< 被诵经影响 */
    ENCH_INNER_FLAME,           /**< 内心火焰 */
#if TAG_MAJOR_VERSION == 34
    ENCH_OLD_ROUSED,
#endif
    ENCH_BREATH_WEAPON,         /**< 呼吸武器计时器 */
#if TAG_MAJOR_VERSION == 34
    ENCH_DEATHS_DOOR,
#endif
    ENCH_ROLLING,               /**< 滚动状态（滚石甲虫） */
#if TAG_MAJOR_VERSION == 34
    ENCH_OZOCUBUS_ARMOUR,
#endif
    ENCH_WRETCHED,             /**< 怪物变异的抽象占位符 */
    ENCH_ABILITY_COOLDOWN,     /**< 能力冷却 */
    ENCH_WORD_OF_RECALL,        /**< 咏唱召回之语 */
    ENCH_INJURY_BOND,          /**< 伤害契约 */
#if TAG_MAJOR_VERSION == 34
    ENCH_WATER_HOLD,           /**< 水中窒息（沉默+窒息伤害） */
#endif
    ENCH_FLAYED,               /**< 剥皮状态 */
    ENCH_HAUNTING,              /**< 萦绕状态 */
#if TAG_MAJOR_VERSION == 34
    ENCH_RETCHING,
#endif
    ENCH_WEAK,                  /**< 虚弱状态 */
    ENCH_DIMENSION_ANCHOR,     /**< 维度锚定 */
#if TAG_MAJOR_VERSION == 34
    ENCH_AWAKEN_VINES,
    ENCH_CONTROL_WINDS,
    ENCH_WIND_AIDED,
    ENCH_SUMMON_CAPPED,        /**< 因达到召唤上限而快速驱散 */
#endif
    ENCH_TOXIC_RADIANCE,       /**< 毒性辐射 */
#if TAG_MAJOR_VERSION == 34
    ENCH_GRASPING_ROOTS_SOURCE, /**< 并未被困住，但会缠住他人 */
#endif
    ENCH_CONSTRICTED,          /**< 被勒紧 */
    ENCH_SPELL_CHARGED,         /**< 法术充能 */
    ENCH_FIRE_VULN,            /**< 易燃状态 */
    ENCH_POLAR_VORTEX_COOLDOWN, /**< 极地漩涡冷却 */
    ENCH_MERFOLK_AVATAR_SONG,   /**< 人鱼化身之歌 */
    ENCH_BARBS,                 /**< 倒刺状态 */
#if TAG_MAJOR_VERSION == 34
    ENCH_BUILDING_CHARGE,
#endif
    ENCH_POISON_VULN,          /**< 中毒易感 */
#if TAG_MAJOR_VERSION == 34
    ENCH_ICEMAIL,
#endif
    ENCH_AGILE,                /**< 敏捷状态 */
    ENCH_FROZEN,                /**< 冰冻状态 */
#if TAG_MAJOR_VERSION == 34
    ENCH_EPHEMERAL_INFUSION,
#endif
    ENCH_SIGN_OF_RUIN,         /**< 毁灭印记 */
#if TAG_MAJOR_VERSION == 34
    ENCH_GRAND_AVATAR,
#endif
    ENCH_SAP_MAGIC,             /**< 吸取魔法 */
#if TAG_MAJOR_VERSION == 34
    ENCH_SHROUD,
#endif
    ENCH_PHANTOM_MIRROR,        /**< 幻影镜像 */
    ENCH_NEUTRAL_BRIBED,        /**< 中立生物被贿赂 */
    ENCH_FRIENDLY_BRIBED,       /**< 友好生物被贿赂 */
    ENCH_CORROSION,             /**< 腐蚀状态 */
#if TAG_MAJOR_VERSION == 34
    ENCH_GOLD_LUST,
#endif
    ENCH_DRAINED,               /**< 被抽取状态 */
    ENCH_DEFLECT_MISSILES,     /**< 偏转飞弹 */
#if TAG_MAJOR_VERSION == 34
    ENCH_OLD_DEFLECT_MISSILES,
    ENCH_NEGATIVE_VULN,
    ENCH_CONDENSATION_SHIELD,
#endif
    ENCH_RESISTANCE,            /**< 抗性状态 */
    ENCH_HEXED,                 /**< 诅咒状态 */
#if TAG_MAJOR_VERSION == 34
    ENCH_BONE_ARMOUR,
    ENCH_CHANT_FIRE_STORM,      /**< 咏唱火焰风暴 */
    ENCH_CHANT_WORD_OF_ENTROPY, /**< 咏唱熵之语 */
    ENCH_BRILLIANCE_AURA,       /**< 聪慧光环 */
#endif
    ENCH_EMPOWERED_SPELLS,     /**< 法术强化（受上述影响） */
    ENCH_GOZAG_INCITE,          /**< 戈扎格煽动 */
    ENCH_PAIN_BOND,             /**< 痛苦契约（受上述影响） */
    ENCH_IDEALISED,             /**< 理想化状态 */
    ENCH_BOUND_SOUL,            /**< 束缚灵魂 */
    ENCH_INFESTATION,           /**< 感染状态 */
    ENCH_STILL_WINDS,           /**< 静止之风 */
    ENCH_RING_OF_THUNDER,       /**< 雷霆之环 */
#if TAG_MAJOR_VERSION == 34
    ENCH_WHIRLWIND_PINNED,
    ENCH_VORTEX,
    ENCH_VORTEX_COOLDOWN,
    ENCH_VILE_CLUTCH_OLD,
#endif
    ENCH_FLOODED,               /**< 淹没状态 */
    ENCH_RING_OF_FLAMES,        /**< 烈焰之环 */
    ENCH_RING_OF_CHAOS,         /**< 混沌之环 */
    ENCH_RING_OF_MUTATION,      /**< 变异之环 */
    ENCH_RING_OF_FOG,           /**< 迷雾之环 */
    ENCH_RING_OF_ICE,           /**< 寒冰之环 */
    ENCH_RING_OF_MISERY,        /**< 苦难之环 */
    ENCH_RING_OF_ACID,          /**< 酸液之环 */
    ENCH_RING_OF_MIASMA,        /**< 瘴气之环 */
    ENCH_CONCENTRATE_VENOM,     /**< 浓缩毒液 */
    ENCH_FIRE_CHAMPION,         /**< 火焰冠军 */
    ENCH_ANGUISH,               /**< 痛苦状态 */
#if TAG_MAJOR_VERSION == 34
    ENCH_SIMULACRUM,
    ENCH_NECROTISE,
#endif
    ENCH_CONTAM,                /**< 污染状态 */
#if TAG_MAJOR_VERSION == 34
    ENCH_PURSUING,
#endif
    ENCH_BOUND,                 /**< 束缚状态 */
    ENCH_BULLSEYE_TARGET,       /**< 靶心目标 */
    ENCH_VITRIFIED,             /**< 玻璃化 */
    ENCH_INSTANT_CLEAVE,        /**< 即时顺劈 */
    ENCH_PROTEAN_SHAPESHIFTING, /**< 原始变形 */
    ENCH_SIMULACRUM_SCULPTING,  /**< 模拟雕刻 */
    ENCH_CURSE_OF_AGONY,        /**< 痛苦诅咒 */
    ENCH_CHANNEL_SEARING_RAY,   /**< 引导灼热之光 */
    ENCH_TOUCH_OF_BEOGH,        /**< 比奥格之触 */
    ENCH_VENGEANCE_TARGET,      /**< 复仇目标 */
    ENCH_RIMEBLIGHT,            /**< 霜霉病 */
    ENCH_MAGNETISED,            /**< 磁化状态 */
    ENCH_ARMED,                 /**< 武装状态 */
    ENCH_MISDIRECTED,           /**< 误导状态 */
    ENCH_CHANGED_APPEARANCE,    /**< 外观改变（暗影滑行时玩家暗影的视觉效果） */
    ENCH_SHADOWLESS,            /**< 无影状态 */
    ENCH_DOUBLED_VIGOUR,        /**< 双重活力 */
    ENCH_KINETIC_GRAPNEL,       /**< 动力抓钩 */
    ENCH_TEMPERED,              /**< 回火状态 */
    ENCH_HATCHING,              /**< 孵化状态 */
    ENCH_BLINKITIS,             /**< 闪烁症 */
    ENCH_CHAOS_LACE,            /**< 混乱花边 */
    ENCH_VEXED,                 /**< 烦恼状态 */
    ENCH_DEEP_SLEEP,            /**< 深度睡眠 */
    ENCH_DROWSY,                /**< 困倦状态 */
    ENCH_VAMPIRE_THRALL,        /**< 吸血鬼奴隶 */
    ENCH_PYRRHIC_RECOLLECTION,  /**< 皮洛士式回忆 */
    ENCH_CLOCKWORK_BEE_CAST,    /**< 机械蜂施法 */
    ENCH_PHALANX_BARRIER,       /**< 方阵屏障 */
    ENCH_FIGMENT,               /**< 色素状态 */
    ENCH_PARADOX_TOUCHED,       /**< 悖论触及 */
    ENCH_WARDING,               /**< 守护状态 */
    ENCH_DIMINISHED_SPELLS,     /**< 削弱法术 */
    ENCH_ORB_COOLDOWN,          /**< 宝珠冷却 */
    ENCH_SUNDER_CHARGE,         /**< 破甲冲锋 */
    ENCH_EXPOSED,               /**< 暴露状态 */
    ENCH_BRAMBLE_COOLDOWN,      /**< 荆棘冷却 */
    ENCH_STAMPEDE,              /**< 踩踏状态 */
    // Update enchant_names[] in mon-ench.cc when adding or removing
    // enchantments.
    NUM_ENCHANTMENTS            /**< 附魔类型总数 */
};
