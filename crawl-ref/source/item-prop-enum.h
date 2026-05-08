#pragma once

#include <vector>

#include "tag-version.h"

using std::vector;

/* Don't change the order of any enums in this file unless you are breaking
 * save compatibility. See ../docs/develop/save_compatibility.txt for
 * more details, including how to schedule both the current and future
 * enum orders.
 *
 * If you do break compatibility and change the order, be sure to change
 * rltiles/dc-item.txt to match.
 */

/**
 * @brief 护甲类型枚举
 * @details 定义了游戏中所有可穿戴护甲的类型。注意：普通护甲和盾牌的顺序对于
 *          _upgrade_body_armour 和盾牌相关逻辑很重要。通过 TAG_MAJOR_VERSION
 *          控制旧版本与新版本之间的兼容性。
 */
enum armour_type
{
    ARM_ROBE,                           /**< 长袍，顺序对 _upgrade_body_armour 很重要 */
    ARM_FIRST_MUNDANE_BODY = ARM_ROBE,  /**< 第一件普通身体护甲 */
    ARM_LEATHER_ARMOUR,                 /**< 皮甲 */
    ARM_RING_MAIL,                      /**< 环甲 */
    ARM_SCALE_MAIL,                     /**< 鳞甲 */
    ARM_CHAIN_MAIL,                     /**< 锁甲 */
    ARM_PLATE_ARMOUR,                   /**< 板甲 */
    ARM_LAST_MUNDANE_BODY = ARM_PLATE_ARMOUR, /**< 最后一件普通身体护甲 */
#if TAG_MAJOR_VERSION > 34
    ARM_CRYSTAL_PLATE_ARMOUR,           /**< 水晶板甲（高版本新增） */
#endif

    ARM_CLOAK,                          /**< 斗篷 */
#if TAG_MAJOR_VERSION > 34
    ARM_SCARF,                          /**< 围巾（高版本新增） */
#endif

#if TAG_MAJOR_VERSION == 34
    ARM_CAP,                            /**< 帽子（旧版本） */
#endif
    ARM_HAT,                            /**< 软帽 */
    ARM_HELMET,                         /**< 头盔 */

    ARM_GLOVES,                         /**< 手套 */

    ARM_BOOTS,                          /**< 靴子 */

    ARM_BUCKLER,                        /**< 小圆盾，盾牌顺序很重要 */
    ARM_FIRST_SHIELD = ARM_BUCKLER,     /**< 第一面盾牌 */
    ARM_KITE_SHIELD,                    /**< 风筝盾 */
    ARM_TOWER_SHIELD,                   /**< 塔盾 */
    ARM_LAST_SHIELD = ARM_TOWER_SHIELD, /**< 最后一面盾牌 */
#if TAG_MAJOR_VERSION > 34
    ARM_ORB,                            /**< 宝珠（高版本新增） */
#endif

#if TAG_MAJOR_VERSION == 34
    ARM_CRYSTAL_PLATE_ARMOUR,           /**< 水晶板甲（旧版本位置） */
#endif

    ARM_ANIMAL_SKIN,                    /**< 动物皮毛（变形者专用） */

#if TAG_MAJOR_VERSION == 34
    ARM_TROLL_HIDE,                     /**< 巨魔皮（旧版本） */
#endif
    ARM_TROLL_LEATHER_ARMOUR,           /**< 巨魔皮甲 */

#if TAG_MAJOR_VERSION == 34
    ARM_FIRE_DRAGON_HIDE,               /**< 火龙皮（旧版本） */
#endif
    ARM_FIRE_DRAGON_ARMOUR,             /**< 火龙护甲 */
#if TAG_MAJOR_VERSION == 34
    ARM_ICE_DRAGON_HIDE,                /**< 冰龙皮（旧版本） */
#endif
    ARM_ICE_DRAGON_ARMOUR,              /**< 冰龙护甲 */
#if TAG_MAJOR_VERSION == 34
    ARM_STEAM_DRAGON_HIDE,              /**< 蒸汽龙皮（旧版本） */
#endif
    ARM_STEAM_DRAGON_ARMOUR,            /**< 蒸汽龙护甲 */
#if TAG_MAJOR_VERSION == 34
    ARM_ACID_DRAGON_HIDE,               /**< 酸液龙皮（旧版本） */
#endif
    ARM_ACID_DRAGON_ARMOUR,             /**< 酸液龙护甲 */
#if TAG_MAJOR_VERSION == 34
    ARM_STORM_DRAGON_HIDE,              /**< 风暴龙皮（旧版本） */
#endif
    ARM_STORM_DRAGON_ARMOUR,            /**< 风暴龙护甲 */
#if TAG_MAJOR_VERSION == 34
    ARM_GOLDEN_DRAGON_HIDE,             /**< 金龙皮（旧版本） */
#endif
    ARM_GOLDEN_DRAGON_ARMOUR,           /**< 金龙护甲 */
#if TAG_MAJOR_VERSION == 34
    ARM_SWAMP_DRAGON_HIDE,              /**< 沼泽龙皮（旧版本） */
#endif
    ARM_SWAMP_DRAGON_ARMOUR,            /**< 沼泽龙护甲 */
#if TAG_MAJOR_VERSION == 34
    ARM_PEARL_DRAGON_HIDE,              /**< 珍珠龙皮（旧版本） */
#endif
    ARM_PEARL_DRAGON_ARMOUR,            /**< 珍珠龙护甲 */
#if TAG_MAJOR_VERSION > 34
    ARM_SHADOW_DRAGON_ARMOUR,           /**< 影龙护甲（高版本新增） */
    ARM_QUICKSILVER_DRAGON_ARMOUR,      /**< 水银龙护甲（高版本新增） */
#endif

#if TAG_MAJOR_VERSION == 34
    ARM_CENTAUR_BARDING,                /**< 半人马装甲（旧版本） */
#endif
    ARM_BARDING,                        /**< 坐骑装甲 */

#if TAG_MAJOR_VERSION == 34
    ARM_SHADOW_DRAGON_HIDE,             /**< 影龙皮（旧版本） */
    ARM_SHADOW_DRAGON_ARMOUR,           /**< 影龙护甲（旧版本） */
    ARM_QUICKSILVER_DRAGON_HIDE,        /**< 水银龙皮（旧版本） */
    ARM_QUICKSILVER_DRAGON_ARMOUR,      /**< 水银龙护甲（旧版本） */
    ARM_SCARF,                          /**< 围巾（旧版本） */
    ARM_ORB,                            /**< 宝珠（旧版本） */
#endif

    NUM_ARMOURS                         /**< 护甲类型总数 */
};

/**
 * @brief 护甲属性类型枚举
 * @details 用于查询护甲的基础属性值。
 */
enum armour_property_type
{
    PARM_AC,        /**< 护甲值（AC） */
    PARM_EVASION,   /**< 闪避修正 */
};

/**
 * @brief 禁止附魔/铭刻的常量标记
 */
const int SP_FORBID_EGO   = -1;
/**
 * @brief 禁止铭刻的常量标记（武器品牌）
 */
const int SP_FORBID_BRAND = -1;
/**
 * @brief 粉碎效果的阈值
 * @details 当累积粉碎层数达到该值时触发粉碎效果。
 */
const int SUNDERING_THRESHOLD = 5;

/**
 * @brief 武器品牌/附魔类型枚举
 * @details 定义了武器可以拥有的各种特殊效果（品牌）。
 *          存储于 item_def.special 字段中。修改此枚举时需要同步更新
 *          _debug_acquirement_stats 和 _str_to_ego 函数。
 */
enum brand_type // item_def.special
{
    SPWPN_FORBID_BRAND = -1,    /**< 禁用铭刻的标记 */
    SPWPN_NORMAL,               /**< 无品牌/普通武器 */
    SPWPN_FLAMING,              /**< 火焰附魔：额外火焰伤害 */
    SPWPN_FREEZING,             /**< 冰冻附魔：额外冰冻伤害 */
    SPWPN_HOLY_WRATH,           /**< 神圣愤怒：对不死族/恶魔额外伤害 */
    SPWPN_ELECTROCUTION,        /**< 电击：几率造成电击麻痹 */
#if TAG_MAJOR_VERSION == 34
    SPWPN_ORC_SLAYING,          /**< 兽人杀手（旧版本） */
    SPWPN_DRAGON_SLAYING,       /**< 龙类杀手（旧版本） */
#endif
    SPWPN_VENOM,                /**< 毒素：几率附加中毒 */
    SPWPN_PROTECTION,           /**< 防护：提供额外AC */
    SPWPN_DRAINING,             /**< 吸取：降低敌人等级并治疗使用者 */
    SPWPN_SPEED,                /**< 迅捷：更快的攻击速度 */
    SPWPN_HEAVY,                /**< 沉重：额外伤害但降低命中 */
#if TAG_MAJOR_VERSION == 34
    SPWPN_FLAME,                /**< 火焰（仅远程武器，旧版本） */
    SPWPN_FROST,                /**< 冰霜（仅远程武器，旧版本） */
#endif
    SPWPN_VAMPIRISM,            /**< 吸血：攻击时回复HP */
    SPWPN_PAIN,                 /**< 痛苦：基于死灵技能造成额外伤害 */
    SPWPN_ANTIMAGIC,            /**< 反魔法：降低目标魔法能力 */
    SPWPN_DISTORTION,           /**< 扭曲：造成空间扭曲伤害，可能误伤自己 */
#if TAG_MAJOR_VERSION == 34
    SPWPN_REACHING,             /**< 延伸（旧版本） */
    SPWPN_RETURNING,            /**< 回旋（旧版本） */
#endif
    SPWPN_CHAOS,                /**< 混沌：随机附加各种元素效果 */
#if TAG_MAJOR_VERSION == 34
    SPWPN_EVASION,              /**< 闪避（旧版本） */
    MAX_GHOST_BRAND = SPWPN_EVASION, /**< 幽灵可使用的最大品牌索引 */
#else
    MAX_GHOST_BRAND = SPWPN_CHAOS,   /**< 幽灵可使用的最大品牌索引 */
#endif

#if TAG_MAJOR_VERSION == 34
    SPWPN_CONFUSE,              /**< 混乱（仅混乱之触技能使用，旧版本） */
#endif
    SPWPN_PENETRATION,          /**< 穿透：攻击穿透目标 */
    SPWPN_REAPING,              /**< 收割：击杀后几率召唤友方灵魂 */
    SPWPN_SPECTRAL,             /**< 灵体：攻击产生灵体分身 */
    SPWPN_REBUKE,               /**< 斥责：几率使敌人畏惧 */
    SPWPN_VALOUR,               /**< 勇武：击杀后获得临时力量加成 */
    SPWPN_ENTANGLING,           /**< 缠绕：攻击时几率缠绕敌人 */
    SPWPN_SUNDERING,            /**< 粉碎：累积粉碎层数后造成额外伤害 */
    SPWPN_CONCUSSION,           /**< 震荡：远程攻击几率击晕目标 */
    SPWPN_DEVIOUS,              /**< 诡诈：攻击时几率施加多种负面效果 */

// From this point on save compat is irrelevant.
    NUM_REAL_SPECIAL_WEAPONS,   /**< 真实特殊武器品牌数量（存档兼容分界点） */

    SPWPN_ACID,                 /**< 酸液：酸液咬击和朋克武器效果 */
#if TAG_MAJOR_VERSION > 34
    SPWPN_CONFUSE,              /**< 混乱（仅混乱之触技能使用，高版本） */
#endif
    SPWPN_WEAKNESS,             /**< 衰弱：衰弱刺击效果 */
    SPWPN_VULNERABILITY,        /**< 易伤：恶魔之触效果 */
    SPWPN_FOUL_FLAME,           /**< 邪焰：潘多洛领主和卓越武器效果 */
    SPWPN_DEBUG_RANDART,        /**< 调试用随机神器标记 */
    NUM_SPECIAL_WEAPONS,        /**< 特殊武器品牌总数 */
};

/**
 * @brief 尸体类型枚举
 * @details 定义怪物的尸体可以呈现的状态。
 */
enum corpse_type
{
    CORPSE_BODY,    /**< 完整尸体（可食用） */
    CORPSE_SKELETON,/**< 骨架（已被啃食或随时间腐烂的残余） */
};

/**
 * @brief 武器所需手持数枚举
 */
enum hands_reqd_type
{
    HANDS_ONE,      /**< 单手武器 */
    HANDS_TWO,      /**< 双手武器 */
};

/**
 * @brief 珠宝类型枚举
 * @details 包含戒指和护身符两种子类型。戒指和护身符的枚举值不应重叠，
 *          护身符从数值35开始。修改时需要注意存档兼容性。
 */
enum jewellery_type
{
#if TAG_MAJOR_VERSION == 34
    RING_REGENERATION,              /**< 再生戒指（旧版本） */
#endif
    RING_PROTECTION,                /**< 防护戒指 */
    RING_FIRST_RING = RING_PROTECTION, /**< 第一枚戒指 */
    RING_PROTECTION_FROM_FIRE,      /**< 防火戒指 */
    RING_POISON_RESISTANCE,         /**< 毒抗戒指 */
    RING_PROTECTION_FROM_COLD,      /**< 防寒戒指 */
    RING_STRENGTH,                  /**< 力量戒指 */
    RING_SLAYING,                   /**< 杀戮戒指（提高命中和伤害） */
    RING_SEE_INVISIBLE,             /**< 看破隐形戒指 */
    RING_RESIST_CORROSION,          /**< 抗腐蚀戒指 */
#if TAG_MAJOR_VERSION == 34
    RING_ATTENTION,                 /**< 警觉戒指（旧版本） */
    RING_TELEPORTATION,             /**< 传送戒指（旧版本） */
#endif
    RING_EVASION,                   /**< 闪避戒指 */
#if TAG_MAJOR_VERSION == 34
    RING_SUSTAIN_ATTRIBUTES,        /**< 属性维持戒指（旧版本） */
#endif
    RING_STEALTH,                   /**< 潜行戒指 */
    RING_DEXTERITY,                 /**< 敏捷戒指 */
    RING_INTELLIGENCE,              /**< 智力戒指 */
    RING_WIZARDRY,                  /**< 法术戒（降低法术失败率） */
    RING_MAGICAL_POWER,             /**< 魔力戒指（增加MP上限） */
    RING_FLIGHT,                    /**< 飞行戒指 */
    RING_POSITIVE_ENERGY,           /**< 正能量防护戒指（防吸血/吸取） */
    RING_WILLPOWER,                 /**< 意志力戒指（提升意志豁免） */
#if TAG_MAJOR_VERSION == 34
    RING_FIRE,                      /**< 火焰戒指（旧版本） */
    RING_ICE,                       /**< 寒冰戒指（旧版本） */
    RING_TELEPORT_CONTROL,          /**< 传送控制戒指（旧版本） */
#endif
    NUM_RINGS,                      /**< 戒指数量总数，应作为最后一个戒指值，不得与护身符重叠 */
                                       //   with amulets!
    // RINGS after num_rings are for unique types for artefacts
    //   (no non-artefact version).
    // Currently none.
    // XXX: trying to add one doesn't actually work

#if TAG_MAJOR_VERSION == 34
    AMU_RAGE = 35,                  /**< 狂暴护身符（旧版本） */
    AMU_FIRST_AMULET = AMU_RAGE,    /**< 第一个护身符 */
    AMU_HARM,                       /**< 加害护身符（旧版本） */
#endif
#if TAG_MAJOR_VERSION > 34
    AMU_ACROBAT = 35,               /**< 特技护身符（跳跃不消耗回合） */
    AMU_FIRST_AMULET = AMU_ACROBAT, /**< 第一个护身符 */
#elif TAG_MAJOR_VERSION == 34
    AMU_ACROBAT,                    /**< 特技护身符（旧版本） */
#endif
    AMU_MANA_REGENERATION,          /**< 魔力回复护身符 */
#if TAG_MAJOR_VERSION == 34
    AMU_THE_GOURMAND,               /**< 美食家护身符（旧版本） */
    AMU_CONSERVATION,               /**< 保存护身符（旧版本） */
    AMU_CONTROLLED_FLIGHT,          /**< 可控飞行护身符（旧版本） */
    AMU_INACCURACY,                 /**< 不准护身符（旧版本） */
#endif
    AMU_NOTHING,                    /**< 虚空护身符（外观似护身符但无效） */
    AMU_GUARDIAN_SPIRIT,            /**< 守护之灵护身符（HP过低时消耗MP） */
    AMU_FAITH,                      /**< 信仰护身符（加速虔诚度积累） */
    AMU_REFLECTION,                 /**< 反射护身符（几率反弹投射物） */
    AMU_REGENERATION,               /**< 再生护身符（加速HP恢复） */
    AMU_WILDSHAPE,                  /**< 野性变形护身符 */
    AMU_CHEMISTRY,                  /**< 化学护身符（提高药水效果） */
    AMU_DISSIPATION,                /**< 消散护身符（魔法伤害转换为MP消耗） */

    NUM_JEWELLERY                   /**< 珠宝类型总数 */
};

/**
 * @brief 杂项物品类型枚举
 * @details 包括各种特殊用途的消耗品和可激活物品。
 *          杂项物品的类型较为多样，既有一次性消耗品也有可重复使用的工具。
 */
enum misc_item_type
{
#if TAG_MAJOR_VERSION == 34
    MISC_BOTTLED_EFREET,            /**< 瓶中火巨灵（旧版本） */
    MISC_FAN_OF_GALES,              /**< 疾风之扇（旧版本） */
    MISC_LAMP_OF_FIRE,              /**< 火焰灯（旧版本） */
    MISC_STONE_OF_TREMORS,          /**< 地震石（旧版本） */
    MISC_BUGGY_LANTERN_OF_SHADOWS,  /**< 阴影灯笼（旧版本，有bug） */
#endif
    MISC_HORN_OF_GERYON,            /**< 革律翁之角（召唤牛头怪） */
    MISC_BOX_OF_BEASTS,             /**< 野兽之盒（召唤随机野兽） */
#if TAG_MAJOR_VERSION == 34
    MISC_CRYSTAL_BALL_OF_ENERGY,    /**< 能量水晶球（旧版本） */
    MISC_BUGGY_EBONY_CASKET,        /**< 乌木盒（旧版本，有bug） */
#endif
    MISC_LIGHTNING_ROD,             /**< 闪电杖（范围内造成闪电伤害） */

#if TAG_MAJOR_VERSION == 34
    MISC_DECK_OF_ESCAPE,            /**< 逃脱牌组（旧版本） */
    MISC_FIRST_DECK = MISC_DECK_OF_ESCAPE, /**< 第一副牌组 */
    MISC_DECK_OF_DESTRUCTION,       /**< 毁灭牌组（旧版本） */
    MISC_DECK_OF_DUNGEONS,          /**< 地城牌组（旧版本） */
    MISC_DECK_OF_SUMMONING,         /**< 召唤牌组（旧版本） */
    MISC_DECK_OF_WONDERS,           /**< 奇迹牌组（旧版本） */
    MISC_DECK_OF_PUNISHMENT,        /**< 惩罚牌组（旧版本） */
    MISC_DECK_OF_WAR,               /**< 战争牌组（旧版本） */
    MISC_DECK_OF_CHANGES,           /**< 变化牌组（旧版本） */
    MISC_DECK_OF_DEFENCE,           /**< 防御牌组（旧版本） */
    MISC_LAST_DECK = MISC_DECK_OF_DEFENCE, /**< 最后一副牌组 */

    MISC_RUNE_OF_ZOT,               /**< 佐特符文（旧版本） */
#endif

    MISC_QUAD_DAMAGE,               /**< 四倍伤害（仅速度挑战模式） */

    MISC_PHIAL_OF_FLOODS,           /**< 洪水药剂（召唤水域） */
    MISC_SACK_OF_SPIDERS,           /**< 蜘蛛袋（释放蜘蛛） */
    MISC_ZIGGURAT,                  /**< 金字形神塔（召唤通天塔入口） */

    MISC_PHANTOM_MIRROR,            /**< 幻影之镜（复制敌人） */
#if TAG_MAJOR_VERSION == 34
    MISC_DECK_OF_ODDITIES,          /**< 奇物牌组（旧版本） */
    MISC_XOMS_CHESSBOARD,           /**< 柯森的棋盘（旧版本） */
#endif
    MISC_TIN_OF_TREMORSTONES,       /**< 震颤石罐（投掷造成地震效果） */
    MISC_CONDENSER_VANE,            /**< 冷凝扇叶（制造雾气云） */
    MISC_GRAVITAMBOURINE,           /**< 引力铃鼓（牵引敌人） */
    MISC_SHOP_VOUCHER,              /**< 商店礼券（获得商店折扣） */

    NUM_MISCELLANY,                 /**< 杂项物品总数 */
    MISC_DECK_UNKNOWN = NUM_MISCELLANY, /**< 未知牌组类型 */
};

// in no particular order (but we need *a* fixed order for dbg-scan)
const vector<misc_item_type> misc_types =
{
#if TAG_MAJOR_VERSION == 34
    MISC_FAN_OF_GALES,
    MISC_LAMP_OF_FIRE,
    MISC_STONE_OF_TREMORS,
    MISC_BUGGY_LANTERN_OF_SHADOWS,
#endif
    MISC_HORN_OF_GERYON, MISC_BOX_OF_BEASTS,
#if TAG_MAJOR_VERSION == 34
    MISC_CRYSTAL_BALL_OF_ENERGY,
#endif
    MISC_LIGHTNING_ROD, MISC_PHIAL_OF_FLOODS,
    MISC_QUAD_DAMAGE,
    MISC_SACK_OF_SPIDERS,
    MISC_PHANTOM_MIRROR,
#if TAG_MAJOR_VERSION == 34
    MISC_XOMS_CHESSBOARD,
#endif
    MISC_ZIGGURAT,
#if TAG_MAJOR_VERSION == 34
    MISC_BOTTLED_EFREET, MISC_BUGGY_EBONY_CASKET,
#endif
    MISC_TIN_OF_TREMORSTONES,
    MISC_CONDENSER_VANE,
    MISC_GRAVITAMBOURINE,
    MISC_SHOP_VOUCHER,
};

/**
 * @brief 投射物类型枚举
 * @details 定义所有可投掷或发射的弹药类型。
 */
enum missile_type
{
    MI_DART,        /**< 飞镖 */
#if TAG_MAJOR_VERSION == 34
    MI_NEEDLE,      /**< 针（旧版本，仅吹箭使用） */
    MI_ARROW,       /**< 箭矢（旧版本） */
    MI_BOLT,        /**< 弩箭（旧版本） */
#endif
    MI_JAVELIN,     /**< 标枪 */

    MI_STONE,       /**< 石头 */
    MI_LARGE_ROCK,  /**< 大石块 */
#if TAG_MAJOR_VERSION == 34
    MI_SLING_BULLET,/**< 弹弓弹丸（旧版本） */
#endif
    MI_THROWING_NET,/**< 投掷网 */
    MI_BOOMERANG,   /**< 回旋镖 */

#if TAG_MAJOR_VERSION == 34
    MI_SLUG,        /**< 弹丸（旧版本） */
#endif

    NUM_MISSILES,   /**< 投射物类型总数 */
};

/**
 * @brief 符文类型枚举
 * @details 符文是游戏中各个分支地城的通关证明，收集足够数量后即可进入Zot。
 */
enum rune_type
{
    RUNE_SWAMP,         /**< 沼泽符文 */
    RUNE_SNAKE,         /**< 蛇穴符文 */
    RUNE_SHOALS,        /**< 浅滩符文 */
    RUNE_SLIME,         /**< 黏液符文 */
    RUNE_ELF,           /**< 精灵符文（仅速度挑战模式使用） */
    RUNE_VAULTS,        /**< 金库符文 */
    RUNE_TOMB,          /**< 古墓符文 */

    RUNE_DIS,           /**< 地狱-迪斯符文 */
    RUNE_GEHENNA,       /**< 地狱-火湖符文 */
    RUNE_COCYTUS,       /**< 地狱-冥河符文 */
    RUNE_TARTARUS,      /**< 地狱-塔尔塔罗斯符文 */

    RUNE_ABYSSAL,       /**< 深渊符文 */

    RUNE_DEMONIC,       /**< 恶魔符文 */

    // 顺序必须与怪物定义匹配
    RUNE_MNOLEG,        /**< 诺莱格符文（独有怪物掉落） */
    RUNE_LOM_LOBON,     /**< 洛姆·洛本符文（独有怪物掉落） */
    RUNE_CEREBOV,       /**< 塞瑞波夫符文（独有怪物掉落） */
    RUNE_GLOORX_VLOQ,   /**< 格洛克斯·弗洛克符文（独有怪物掉落） */

    RUNE_SPIDER,        /**< 蜘蛛符文 */
    RUNE_FOREST,        /**< 森林符文（仅速度挑战模式使用） */
    NUM_RUNE_TYPES      /**< 符文类型总数 */
};

/**
 * @brief 宝石类型枚举
 * @details 宝石是 Zot 的另一种替代通关收集品，顺序大致与 branch_type 匹配。
 */
enum gem_type
{
    GEM_DUNGEON,    /**< 地牢宝石 */
#if TAG_MAJOR_VERSION == 34
    GEM_ORC,        /**< 兽人矿场宝石（旧版本） */
#endif
    GEM_ELF,        /**< 精灵巢穴宝石 */
    GEM_LAIR,       /**< 巢穴宝石 */
    GEM_SWAMP,      /**< 沼泽宝石 */
    GEM_SHOALS,     /**< 浅滩宝石 */
    GEM_SNAKE,      /**< 蛇穴宝石 */
    GEM_SPIDER,     /**< 蜘蛛巢宝石 */
    GEM_SLIME,      /**< 黏液洞穴宝石 */
    GEM_VAULTS,     /**< 金库宝石 */
    GEM_CRYPT,      /**< 墓地宝石 */
    GEM_TOMB,       /**< 古墓宝石 */
    GEM_DEPTHS,     /**< 深渊宝石 */
    GEM_ZOT,        /**< 佐特宝石 */
    NUM_GEM_TYPES   /**< 宝石类型总数 */
};

/**
 * @brief 卷轴类型枚举
 * @details 定义游戏中所有可用卷轴。卷轴大多为一次性消耗品，拥有即时效果。
 *          修改时需注意存档兼容性。
 */
enum scroll_type
{
    SCR_IDENTIFY,           /**< 鉴定卷轴 */
    SCR_TELEPORTATION,      /**< 传送卷轴 */
    SCR_FEAR,               /**< 恐惧卷轴（驱散附近敌人） */
    SCR_NOISE,              /**< 噪音卷轴（制造巨大噪音） */
#if TAG_MAJOR_VERSION == 34
    SCR_REMOVE_CURSE,       /**< 移除诅咒卷轴（旧版本） */
#endif
    SCR_SUMMONING,          /**< 召唤卷轴（召唤随机友军） */
    SCR_ENCHANT_WEAPON,     /**< 武器附魔卷轴 */
    SCR_ENCHANT_ARMOUR,     /**< 护甲附魔卷轴 */
    SCR_TORMENT,            /**< 折磨卷轴（对所有生物造成伤害减半） */
#if TAG_MAJOR_VERSION == 34
    SCR_RANDOM_USELESSNESS, /**< 随机无用卷轴（旧版本） */
    SCR_CURSE_WEAPON,       /**< 诅咒武器卷轴（旧版本） */
    SCR_CURSE_ARMOUR,       /**< 诅咒护甲卷轴（旧版本） */
#endif
    SCR_IMMOLATION,         /**< 献祭卷轴（引爆周围燃烧尸体） */
    SCR_BLINKING,           /**< 闪烁卷轴（短距离传送） */
    SCR_REVELATION,         /**< 揭示卷轴（在地图上显示相邻房间布局） */
    SCR_FOG,                /**< 迷雾卷轴（生成浓雾云） */
    SCR_ACQUIREMENT,        /**< 获取卷轴（获得一件随机高质量装备） */
#if TAG_MAJOR_VERSION == 34
    SCR_ENCHANT_WEAPON_II,  /**< 武器附魔卷轴II（旧版本） */
#endif
    SCR_BRAND_WEAPON,       /**< 武器铭刻卷轴（给武器附加品牌） */
#if TAG_MAJOR_VERSION == 34
    SCR_RECHARGING,         /**< 充能卷轴（旧版本） */
    SCR_ENCHANT_WEAPON_III, /**< 武器附魔卷轴III（旧版本） */
    SCR_HOLY_WORD,          /**< 圣言卷轴（旧版本，对不死族造成伤害） */
#endif
    SCR_VULNERABILITY,      /**< 易伤卷轴（降低敌人抗性） */
    SCR_SILENCE,            /**< 沉默卷轴（阻断施法） */
    SCR_AMNESIA,            /**< 遗忘卷轴（遗忘一个随机法术） */
#if TAG_MAJOR_VERSION == 34
    SCR_CURSE_JEWELLERY,    /**< 诅咒珠宝卷轴（旧版本） */
#endif
    SCR_POISON,             /**< 剧毒卷轴（对所有生物造成毒素伤害） */
    SCR_BUTTERFLIES,        /**< 蝴蝶卷轴（召唤大量无害蝴蝶） */
    NUM_SCROLLS             /**< 卷轴类型总数 */
};

/**
 * @brief 护甲特殊附魔（ego）类型枚举
 * @details 定义护甲可以拥有的各种魔法特效。修改时需要同步更新
 *          _debug_acquirement_stats 和 str_to_ego 函数。
 */
enum special_armour_type
{
    SPARM_FORBID_EGO = -1,      /**< 禁用附魔的标记 */
    SPARM_NORMAL,               /**< 无附魔 */
#if TAG_MAJOR_VERSION == 34
    SPARM_RUNNING,              /**< 奔跑（旧版本） */
#endif
    SPARM_FIRE_RESISTANCE,      /**< 火焰抗性 */
    SPARM_COLD_RESISTANCE,      /**< 寒冷抗性 */
    SPARM_POISON_RESISTANCE,    /**< 毒素抗性 */
#if TAG_MAJOR_VERSION > 34
    SPARM_CORROSION_RESISTANCE, /**< 腐蚀抗性（高版本） */
#endif
    SPARM_SEE_INVISIBLE,        /**< 看破隐形 */
    SPARM_INVISIBILITY,         /**< 隐形 */
    SPARM_STRENGTH,             /**< 力量加成 */
    SPARM_DEXTERITY,            /**< 敏捷加成 */
    SPARM_INTELLIGENCE,         /**< 智力加成 */
    SPARM_PONDEROUSNESS,        /**< 笨重（大幅降低移动速度） */
    SPARM_FLYING,               /**< 飞行 */
    SPARM_WILLPOWER,            /**< 意志力加成 */
    SPARM_PROTECTION,           /**< 防护（额外AC） */
    SPARM_STEALTH,              /**< 潜行加成 */
    SPARM_RESISTANCE,           /**< 高级抗性（同时防火防寒） */
    SPARM_POSITIVE_ENERGY,      /**< 正能量防护 */
    SPARM_ARCHMAGI,             /**< 大法师（增强法术伤害） */
#if TAG_MAJOR_VERSION == 34
    SPARM_CORROSION_RESISTANCE, /**< 腐蚀抗性（旧版本） */
#endif
    SPARM_REFLECTION,           /**< 反射（反射投射物） */
    SPARM_SPIRIT_SHIELD,        /**< 灵盾（HP耗尽时消耗MP） */
    SPARM_HURLING,              /**< 投掷强化 */
#if TAG_MAJOR_VERSION == 34
    SPARM_JUMPING,              /**< 跳跃（旧版本） */
#endif
    SPARM_REPULSION,            /**< 排斥光环（降低远程攻击命中率） */
#if TAG_MAJOR_VERSION == 34
    SPARM_CLOUD_IMMUNE,         /**< 云免疫（旧版本） */
#endif
    SPARM_HARM,                 /**< 加害（提升伤害但降低防御） */
    SPARM_SHADOWS,              /**< 暗影（降低光照范围内被发现的几率） */
    SPARM_RAMPAGING,            /**< 横冲直撞（攻击后自动靠近目标） */
    SPARM_INFUSION,             /**< 灌注（施法后加成近战攻击） */
    SPARM_LIGHT,                /**< 光明（提高周围亮度） */
    SPARM_RAGE,                 /**< 狂暴（启用狂暴状态） */
    SPARM_MAYHEM,               /**< 混乱（攻击造成混乱效果） */
    SPARM_GUILE,                /**< 狡诈（降低敌人意志力） */
    SPARM_ENERGY,               /**< 能量（减少MP消耗） */
    SPARM_SNIPING,              /**< 狙击（远程暴击几率提升） */
    SPARM_ICE,                  /**< 冰霜（冰系法术增强） */
    SPARM_FIRE,                 /**< 火焰（火系法术增强） */
    SPARM_AIR,                  /**< 大气（气系法术增强） */
    SPARM_EARTH,                /**< 大地（地系法术增强） */
    SPARM_ARCHERY,              /**< 箭术（远程伤害提升） */
    SPARM_COMMAND,              /**< 统率（增强召唤术） */
    SPARM_DEATH,                /**< 死亡（提高死灵法术伤害） */
    SPARM_RESONANCE,            /**< 共振（增幅物理伤害） */
    SPARM_PARRYING,             /**< 格挡（几率格挡近战攻击） */
    SPARM_GLASS,                /**< 玻璃（大幅提升伤害但降低防御） */
    SPARM_PYROMANIA,            /**< 纵火狂（火焰效果扩散） */
    SPARM_STARDUST,             /**< 星尘（闪避后可触发投射物） */
    SPARM_MESMERISM,            /**< 魅惑（攻击有几率迷惑敌人） */
    SPARM_ATTUNEMENT,           /**< 调谐（增强已装备的法术学校） */
    NUM_REAL_SPECIAL_ARMOURS,   /**< 真实特殊护甲附魔数量 */
    NUM_SPECIAL_ARMOURS,        /**< 特殊护甲附魔总数 */
};

/**
 * @brief 投射物特殊品牌类型枚举
 * @details 定义投射物/弹药可以拥有的特殊效果。修改时需要同步更新 _str_to_ego 函数。
 */
enum special_missile_type // to separate from weapons in general {dlb}
{
    SPMSL_FORBID_BRAND = -1,    /**< 禁用铭刻的标记 */
    SPMSL_NORMAL,               /**< 无品牌 */
    SPMSL_FLAME,                /**< 火焰（额外火焰伤害） */
    SPMSL_FROST,                /**< 冰霜（额外冰冻伤害） */
    SPMSL_POISONED,             /**< 淬毒（造成毒素伤害） */
    SPMSL_CURARE,               /**< 箭毒（仅针类使用，造成剧毒） */
#if TAG_MAJOR_VERSION == 34
    SPMSL_RETURNING,            /**< 回旋（旧版本） */
#endif
    SPMSL_CHAOS,                /**< 混沌（随机附加元素效果） */
#if TAG_MAJOR_VERSION == 34
    SPMSL_PENETRATION,          /**< 穿透（旧版本） */
#endif
    SPMSL_DISPERSAL,            /**< 散逸（传送被击中的目标） */
#if TAG_MAJOR_VERSION == 34
    SPMSL_EXPLODING,            /**< 爆炸（旧版本） */
    SPMSL_STEEL,                /**< 精钢（旧版本） */
#endif
    SPMSL_SILVER,               /**< 银制（对变形生物/恶魔造成额外伤害） */
#if TAG_MAJOR_VERSION == 34
    SPMSL_PARALYSIS,            /**< 麻痹（仅飞镖使用，旧版本） */
    SPMSL_SLOW,                 /**< 减速（旧版本） */
    SPMSL_SLEEP,                /**< 睡眠（旧版本） */
    SPMSL_CONFUSION,            /**< 混乱（旧版本） */
    SPMSL_SICKNESS,             /**< 疾病（旧版本） */
#endif
    SPMSL_FRENZY,               /**< 疯狂（曼陀罗毒刺，使目标狂暴） */
    SPMSL_BLINDING,             /**< 致盲（颠茄毒刺，致盲目标） */
    SPMSL_DISJUNCTION,          /**< 分离（排斥靠近的敌人） */
    NUM_REAL_SPECIAL_MISSILES,  /**< 真实特殊投射物品牌数量 */
    NUM_SPECIAL_MISSILES = NUM_REAL_SPECIAL_MISSILES, /**< 特殊投射物品牌总数 */
};

/**
 * @brief 特殊戒指类型枚举
 * @details 用于区分随机神器戒指和唯一神器戒指，存储于 jewellery env.item[].special 字段。
 */
enum special_ring_type // jewellery env.item[].special values
{
    SPRING_RANDART = 200,   /**< 随机神器戒指 */
    SPRING_UNRANDART = 201, /**< 唯一神器戒指 */
};

/**
 * @brief 魔法杖类型枚举
 * @details 可用于增强对应魔法学派的施法效果。
 */
enum stave_type
{
#if TAG_MAJOR_VERSION == 34
    STAFF_WIZARDRY,         /**< 法术士法杖（旧版本） */
    STAFF_POWER,            /**< 能量法杖（旧版本） */
#endif
    STAFF_FIRE,             /**< 火焰法杖（增强火系法术） */
    STAFF_FIRST_STAFF = STAFF_FIRE, /**< 第一根法杖 */
    STAFF_COLD,             /**< 寒冰法杖（增强冰系法术） */
    STAFF_ALCHEMY,          /**< 炼金法杖（增强毒系/转化类法术） */
#if TAG_MAJOR_VERSION == 34
    STAFF_ENERGY,           /**< 能量法杖（旧版本） */
#endif
    STAFF_NECROMANCY,       /**< 死灵法杖（增强死灵法术） */
    STAFF_CONJURATION,      /**< 咒术法杖（增强咒术系法术） */
#if TAG_MAJOR_VERSION == 34
    STAFF_ENCHANTMENT,      /**< 附魔法杖（旧版本） */
    STAFF_SUMMONING,        /**< 召唤法杖（旧版本） */
#endif
    STAFF_AIR,              /**< 大气法杖（增强气系法术） */
    STAFF_EARTH,            /**< 大地法杖（增强地系法术） */
#if TAG_MAJOR_VERSION == 34
    STAFF_CHANNELLING,      /**< 引导法杖（旧版本） */
#endif
    NUM_STAVES,             /**< 法杖类型总数 */
};

#if TAG_MAJOR_VERSION == 34
/**
 * @brief 魔棒类型枚举（旧版本已移除）
 * @details 在旧版本中是一种可充能的魔法物品类型，后续版本已被移除。
 */
enum rod_type
{
    ROD_LIGHTNING,          /**< 闪电棒 */
    ROD_SWARM,              /**< 虫群棒 */
    ROD_IGNITION,           /**< 点燃棒 */
    ROD_CLOUDS,             /**< 云雾棒 */
    ROD_DESTRUCTION,        /**< 毁灭棒 */
    ROD_INACCURACY,         /**< 不准棒 */
    ROD_WARDING,            /**< 结界棒 */
    ROD_SHADOWS,            /**< 暗影棒 */
    ROD_IRON,               /**< 铁棒 */
    ROD_VENOM,              /**< 毒液棒 */
    NUM_RODS,               /**< 魔棒总数 */
};
#endif

/**
 * @brief 武器类型枚举
 * @details 定义游戏中所有可用的近战和远程武器类型。注意顺序影响存档兼容性。
 */
enum weapon_type
{
    WPN_CLUB,               /**< 木棍 */
    WPN_WHIP,               /**< 皮鞭 */
#if TAG_MAJOR_VERSION == 34
    WPN_HAMMER,             /**< 锤子（旧版本） */
#endif
    WPN_MACE,               /**< 钉头锤 */
    WPN_FLAIL,              /**< 连枷 */
    WPN_MORNINGSTAR,        /**< 晨星锤 */
#if TAG_MAJOR_VERSION == 34
    WPN_SPIKED_FLAIL,       /**< 钉刺连枷（旧版本） */
#endif
    WPN_DIRE_FLAIL,         /**< 恐怖连枷 */
    WPN_EVENINGSTAR,        /**< 暮星锤 */
    WPN_GREAT_MACE,         /**< 巨锤 */

    WPN_DAGGER,             /**< 匕首 */
    WPN_QUICK_BLADE,        /**< 迅刃 */
    WPN_SHORT_SWORD,        /**< 短剑 */
    WPN_RAPIER,             /**< 细剑 */
#if TAG_MAJOR_VERSION > 34
    WPN_ATHAME,             /**< 亚塔侬刀（高版本，魔法用匕首） */
#endif

    WPN_FALCHION,           /**< 弯刀 */
    WPN_LONG_SWORD,         /**< 长剑 */
    WPN_SCIMITAR,           /**< 弯刃大刀 */
    WPN_GREAT_SWORD,        /**< 巨剑 */

    WPN_HAND_AXE,           /**< 手斧 */
    WPN_WAR_AXE,            /**< 战斧 */
    WPN_BROAD_AXE,          /**< 阔斧 */
    WPN_BATTLEAXE,          /**< 战斗斧 */
    WPN_EXECUTIONERS_AXE,   /**< 斩首斧 */

    WPN_SPEAR,              /**< 矛 */
    WPN_TRIDENT,            /**< 三叉戟 */
    WPN_HALBERD,            /**< 戟 */
    WPN_GLAIVE,             /**< 长柄刀 */
    WPN_BARDICHE,           /**< 马刀 */

#if TAG_MAJOR_VERSION == 34
    WPN_BLOWGUN,            /**< 吹箭（旧版本） */
#endif

#if TAG_MAJOR_VERSION > 34
    WPN_HAND_CANNON,        /**< 手炮（高版本） */
#endif
    WPN_ARBALEST,           /**< 弩 */
#if TAG_MAJOR_VERSION > 34
    WPN_TRIPLE_CROSSBOW,    /**< 三发弩（高版本） */
#endif

    WPN_SHORTBOW,           /**< 短弓 */
#if TAG_MAJOR_VERSION > 34
    WPN_ORCBOW,             /**< 兽人弓（高版本） */
#endif
    WPN_LONGBOW,            /**< 长弓 */

#if TAG_MAJOR_VERSION > 34
    WPN_SLING,              /**< 投石索（高版本） */
#endif

    WPN_DEMON_WHIP,         /**< 恶魔鞭 */
    WPN_GIANT_CLUB,         /**< 巨人之棍 */
    WPN_GIANT_SPIKED_CLUB,  /**< 巨人钉刺棍 */

    WPN_DEMON_BLADE,        /**< 恶魔刀 */
    WPN_DOUBLE_SWORD,       /**< 双刃剑 */
    WPN_TRIPLE_SWORD,       /**< 三刃剑 */

    WPN_DEMON_TRIDENT,      /**< 恶魔三叉戟 */
#if TAG_MAJOR_VERSION > 34
    WPN_PARTISAN,           /**< 钺（高版本） */
#endif
#if TAG_MAJOR_VERSION == 34
    WPN_SCYTHE,             /**< 镰刀（旧版本） */
#endif

    WPN_STAFF,              /**< 法杖（仅用于魔法杖的武器统计数据） */
    WPN_QUARTERSTAFF,       /**< 长棍 */
    WPN_LAJATANG,           /**< 辣酱汤棍（独特武器） */

#if TAG_MAJOR_VERSION == 34
    WPN_SLING,              /**< 投石索（旧版本位置） */

    WPN_BLESSED_FALCHION,   /**< 祝福弯刀（旧版本） */
    WPN_BLESSED_LONG_SWORD, /**< 祝福长剑（旧版本） */
    WPN_BLESSED_SCIMITAR,   /**< 祝福弯刃大刀（旧版本） */
    WPN_BLESSED_GREAT_SWORD,/**< 祝福巨剑（旧版本） */
#endif
    WPN_EUDEMON_BLADE,      /**< 善灵刀（神圣武器） */
#if TAG_MAJOR_VERSION == 34
    WPN_BLESSED_DOUBLE_SWORD,   /**< 祝福双刃剑（旧版本） */
    WPN_BLESSED_TRIPLE_SWORD,   /**< 祝福三刃剑（旧版本） */
#endif
    WPN_SACRED_SCOURGE,     /**< 神圣之鞭 */
    WPN_TRISHULA,           /**< 三叉矛（独特武器） */

#if TAG_MAJOR_VERSION == 34
    WPN_FUSTIBALUS,         /**< 投石杖（旧版本） */
    WPN_HAND_CANNON,        /**< 手炮（旧版本位置） */
    WPN_TRIPLE_CROSSBOW,    /**< 三发弩（旧版本位置） */

    WPN_CUTLASS,            /**< 水手弯刀（旧版本） */
    WPN_ORCBOW,             /**< 兽人弓（旧版本位置） */
    WPN_PARTISAN,           /**< 钺（旧版本位置） */
    WPN_ATHAME,             /**< 亚塔侬刀（旧版本位置） */
#endif

    NUM_WEAPONS,            /**< 武器类型总数 */

// special cases
    WPN_UNARMED,            /**< 空手（无武器状态） */
    WPN_UNKNOWN,            /**< 未知武器类型 */
    WPN_RANDOM,             /**< 随机武器类型标记 */
    WPN_VIABLE,             /**< 可行的武器生成类型标记 */
};

/**
 * @brief 武器属性查询类型枚举
 * @details 用于查询武器的各项基础统计数据。
 */
enum weapon_property_type
{
    PWPN_DAMAGE,        /**< 武器基础伤害 */
    PWPN_HIT,           /**< 武器命中加成 */
    PWPN_SPEED,         /**< 武器攻击速度 */
    PWPN_ACQ_WEIGHT,    /**< 武器获取权重（用于生成系统） */
};

/**
 * @brief 武器攻击伤害类型与致命伤害描述枚举
 * @details 定义武器的物理伤害类型和致命一击描述词。
 *          低位（0x0fff）用于伤害类型标志（可叠加），高位（0xf000）用于致命一击描述（互斥）。
 */
enum vorpal_damage_type
{
    // 以下为武器可造成的伤害类型，可以同时设置多个
    DAM_BASH            = 0x0000,       /**< 钝击（非近战武器的撞击） */
    DAM_BLUDGEON        = 0x0001,       /**< 粉碎/碾压伤害 */
    DAM_SLICE           = 0x0002,       /**< 切割/劈砍伤害 */
    DAM_PIERCE          = 0x0004,       /**< 穿刺/突刺伤害 */
    DAM_WHIP            = 0x0008,       /**< 鞭扫伤害 */
    DAM_MAX_TYPE        = DAM_WHIP,     /**< 最大基础伤害类型值 */

    // 以下为用于致命一击（vorpal）武器描述的旧有定义，不应同时设置多个
    DVORP_NONE          = 0x0000,       /**< 无致命描述（非近战武器） */
    DVORP_CRUSHING      = 0x1000,       /**< 粉碎描述 */
    DVORP_SLICING       = 0x2000,       /**< 切割描述 */
    DVORP_PIERCING      = 0x3000,       /**< 穿刺描述 */
    DVORP_CHOPPING      = 0x4000,       /**< 砍劈描述（斧类武器） */
    DVORP_SLASHING      = 0x5000,       /**< 挥砍描述（鞭类武器） */

    DVORP_CLAWING       = 0x6000,       /**< 爪击描述 */
    DVORP_TENTACLE      = 0x7000,       /**< 触手描述 */

    // 以下为将致命描述和伤害类型结合的快捷组合，同样不应同时设置多个
    DAMV_NON_MELEE      = DVORP_NONE     | DAM_BASH,            /**< 非近战武器 */
    DAMV_CRUSHING       = DVORP_CRUSHING | DAM_BLUDGEON,        /**< 粉碎型 */
    DAMV_SLICING        = DVORP_SLICING  | DAM_SLICE,           /**< 切割型 */
    DAMV_PIERCING       = DVORP_PIERCING | DAM_PIERCE,          /**< 穿刺型 */
    DAMV_CHOPPING       = DVORP_CHOPPING | DAM_SLICE,           /**< 砍劈型 */
    DAMV_SLASHING       = DVORP_SLASHING | DAM_WHIP,            /**< 挥砍型 */

    DAM_MASK            = 0x0fff,       /**< 伤害类型掩码（过滤掉致命描述） */
    DAMV_MASK           = 0xf000,       /**< 致命描述掩码（过滤掉伤害类型） */
};

/**
 * @brief 魔杖类型枚举
 * @details 魔杖是拥有有限充能的魔法物品，使用后消耗充能次数。旧版本中移除的魔杖类型
 *          通过 TAG_MAJOR_VERSION == 34 标记以保留存档兼容性。
 */
enum wand_type
{
    WAND_FLAME,                     /**< 火焰魔杖（喷射火焰） */
#if TAG_MAJOR_VERSION == 34
    WAND_FROST_REMOVED,             /**< 冰霜魔杖（已移除） */
    WAND_SLOWING_REMOVED,           /**< 减速魔杖（已移除） */
    WAND_HASTING_REMOVED,           /**< 加速魔杖（已移除） */
    WAND_MAGIC_DARTS_REMOVED,       /**< 魔法飞弹魔杖（已移除） */
    WAND_HEAL_WOUNDS_REMOVED,       /**< 治疗魔杖（已移除） */
#endif
    WAND_PARALYSIS,                 /**< 麻痹魔杖（几率麻痹目标） */
#if TAG_MAJOR_VERSION == 34
    WAND_FIRE_REMOVED,              /**< 火焰喷射魔杖（已移除） */
    WAND_COLD_REMOVED,              /**< 寒冷喷射魔杖（已移除） */
    WAND_CONFUSION_REMOVED,         /**< 混乱魔杖（已移除） */
    WAND_INVISIBILITY_REMOVED,      /**< 隐形魔杖（已移除） */
#endif
    WAND_DIGGING,                   /**< 挖掘魔杖（挖掘墙壁） */
    WAND_ICEBLAST,                  /**< 冰爆魔杖（范围冰霜伤害） */
#if TAG_MAJOR_VERSION == 34
    WAND_TELEPORTATION_REMOVED,     /**< 传送魔杖（已移除） */
    WAND_LIGHTNING_REMOVED,         /**< 闪电魔杖（已移除） */
#endif
    WAND_POLYMORPH,                 /**< 变形魔杖（改变目标形态） */
    WAND_CHARMING,                  /**< 魅惑魔杖（控制目标） */
    WAND_ACID,                      /**< 酸液魔杖（酸液伤害并腐蚀护甲） */
#if TAG_MAJOR_VERSION == 34
    WAND_RANDOM_EFFECTS_REMOVED,    /**< 随机效果魔杖（已移除） */
#endif
    WAND_MINDBURST,                 /**< 心灵爆裂魔杖（精神伤害） */
#if TAG_MAJOR_VERSION == 34
    WAND_CLOUDS_REMOVED,            /**< 云雾魔杖（已移除） */
    WAND_SCATTERSHOT_REMOVED,       /**< 散射魔杖（已移除） */
#endif
    WAND_LIGHT,                     /**< 光明魔杖（照亮周围区域） */
    WAND_QUICKSILVER,               /**< 水银魔杖（解除变形效果） */
    WAND_ROOTS,                     /**< 根须魔杖（缠绕敌人根系） */
    WAND_WARPING,                   /**< 扭曲魔杖（传送并伤害目标） */
    NUM_WANDS                       /**< 魔杖类型总数 */
};

#if TAG_MAJOR_VERSION == 34
/**
 * @brief 食物类型枚举（旧版本已移除）
 * @details 在旧版本中食物是重要的游戏机制，玩家需要定期进食。后续版本移除了饥饿系统。
 */
enum food_type
{
    FOOD_RATION,            /**< 军粮 */
    FOOD_BREAD_RATION,      /**< 面包口粮 */
    FOOD_PEAR,              /**< 梨 */
    FOOD_APPLE,             /**< 苹果 */
    FOOD_CHOKO,             /**< 乔可果（一种游戏内水果） */
    FOOD_ROYAL_JELLY,       /**< 蜂王浆 */
    FOOD_UNUSED,            /**< 未使用（原为蜂王浆和/或披萨） */
    FOOD_FRUIT,             /**< 水果（原为 snozzcumber） */
    FOOD_PIZZA,             /**< 披萨 */
    FOOD_APRICOT,           /**< 杏 */
    FOOD_ORANGE,            /**< 橙子 */
    FOOD_BANANA,            /**< 香蕉 */
    FOOD_STRAWBERRY,        /**< 草莓 */
    FOOD_RAMBUTAN,          /**< 红毛丹 */
    FOOD_LEMON,             /**< 柠檬 */
    FOOD_GRAPE,             /**< 葡萄 */
    FOOD_SULTANA,           /**< 苏丹娜葡萄干 */
    FOOD_LYCHEE,            /**< 荔枝 */
    FOOD_BEEF_JERKY,        /**< 牛肉干 */
    FOOD_CHEESE,            /**< 奶酪 */
    FOOD_SAUSAGE,           /**< 香肠 */
    FOOD_CHUNK,             /**< 肉块（怪物尸体肉块） */
    FOOD_AMBROSIA,          /**< 仙馔蜜酒（特殊效果食物） */
    NUM_FOODS               /**< 食物类型总数 */
};
#endif

/**
 * @brief 物品集合类型枚举
 * @details 用于将相关类型的物品分组，方便批量查询和生成。
 */
enum item_set_type
{
    ITEM_SET_HEX_WANDS,             /**< 诅咒类魔杖集合（瘫痪、麻痹等） */
    ITEM_SET_BEAM_WANDS,            /**< 射线类魔杖集合（火焰、冰爆等） */
    ITEM_SET_BLAST_WANDS,           /**< 爆炸类魔杖集合（范围效果） */
    ITEM_SET_ALLY_SCROLLS,          /**< 召唤友军类卷轴集合 */
    ITEM_SET_AREA_MISCELLANY,       /**< 范围效果类杂项集合 */
    ITEM_SET_ALLY_MISCELLANY,       /**< 召唤友军类杂项集合 */
    ITEM_SET_CONTROL_MISCELLANY,    /**< 控制类杂项集合 */
    NUM_ITEM_SET_TYPES              /**< 物品集合类型总数 */
};

/**
 * @brief 变形护符类型枚举
 * @details 变形护符允许角色变身为各种形态，每种形态提供独特的能力和属性变化。
 *          角色同时只能激活一个变形护符。
 */
enum talisman_type
{
    TALISMAN_QUILL,     /**< 羽毛护符（变身为鸟类形态，远程攻击） */
    TALISMAN_MAW,       /**< 巨口护符（变身为吞噬形态，近战撕咬） */
    TALISMAN_SERPENT,   /**< 蛇护符（变身为蛇形，毒素攻击） */
    TALISMAN_BLADE,     /**< 刀锋护符（变身为刀刃形态，挥砍攻击） */
    TALISMAN_STATUE,    /**< 雕像护符（变身为石像形态，高防御低速度） */
    TALISMAN_DRAGON,    /**< 龙护符（变身为龙形态，强力近战和龙息） */
    TALISMAN_DEATH,     /**< 死亡护符（变身为亡灵形态，吸取生命） */
    TALISMAN_STORM,     /**< 风暴护符（变身为风暴形态，电系攻击） */
    TALISMAN_PROTEAN,   /**< 变形护符（变身为不定型形态，随机变化） */
    TALISMAN_VAMPIRE,   /**< 吸血鬼护符（变身为吸血鬼形态，吸血攻击） */
    TALISMAN_RIMEHORN,  /**< 霜角护符（变身为冰霜形态，冰系攻击） */
    TALISMAN_SPIDER,    /**< 蜘蛛护符（变身为蜘蛛形态，结网和毒素） */
    TALISMAN_HIVE,      /**< 蜂巢护符（变身为蜂群形态，召唤蜜蜂） */
    TALISMAN_AQUA,      /**< 水之护符（变身为水形态，免疫火焰） */
    TALISMAN_SPHINX,    /**< 狮身人面护符（变身为斯芬克斯形态，时间系能力） */
    TALISMAN_WEREWOLF,  /**< 狼人护符（变身为狼人形态，月相相关攻击） */
    TALISMAN_INKWELL,   /**< 墨水瓶护符（变身为墨鱼形态，烟雾和致盲） */
    TALISMAN_FORTRESS,  /**< 堡垒护符（变身为要塞形态，极高防御） */
    TALISMAN_SCARAB,    /**< 圣甲虫护符（变身为圣甲虫形态，滚球攻击） */
    TALISMAN_MEDUSA,    /**< 美杜莎护符（变身为美杜莎形态，石化凝视） */
    TALISMAN_EEL,       /**< 鳗鱼护符（变身为电鳗形态，水中优势和电击） */
    TALISMAN_SPORE,     /**< 孢子护符（变身为真菌形态，孢子扩散和毒雾） */
    NUM_TALISMANS,      /**< 变形护符类型总数 */
};

/**
 * @brief 小饰品类型枚举
 * @details 提供被动增益效果的特殊小物件。
 */
enum bauble_type
{
    BAUBLE_FLUX,        /**< 变化小饰品（造成伤害时改变敌人类型） */
    NUM_BAUBLES,        /**< 小饰品类型总数 */
};

/**
 * @brief 特殊小工具类型枚举
 * @details 定义各种装置/小工具的特殊变体类型。
 */
enum special_gizmo_type
{
    SPGIZMO_NORMAL,         /**< 普通小工具 */
    SPGIZMO_SPELLMOTOR,     /**< 法术引擎小工具（自动施法） */
    SPGIZMO_GADGETEER,      /**< 工匠小工具（增强装置效果） */
    SPGIZMO_REVGUARD,       /**< 反转守卫小工具（反转负面效果） */
    SPGIZMO_AUTODAZZLE,     /**< 自动炫目小工具（自动致盲附近敌人） */
    NUM_GIZMOS,             /**< 小工具类型总数 */
};
