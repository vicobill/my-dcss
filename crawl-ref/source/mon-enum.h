/**
 * @file mon-enum.h
 * @brief 怪物相关枚举定义
 * @details 定义与怪物系统相关的枚举类型，包括攻击类型、攻击效果、召唤类型、
 *          智能等级、栖息地、物品使用、抗性、吼叫类型、僵尸大小和身体形状等。
 *          从 mon-util.h 中提取以减少 mon-util.h 的依赖。
 **/

#pragma once

#include "tag-version.h"

/// 群居怪物舒适范围（格数）
#define HERD_COMFORT_RANGE 6

// TODO: Unify this and a player_equivalent (if applicable)
// and move into attack.h
/** 攻击类型
 * @details 定义怪物可使用的各种物理攻击方式。
 */
enum attack_type
{
    AT_NONE,                /**< 无攻击 */
    AT_HIT,                 /**< 打击（包括武器攻击） */
    AT_FIRST_ATTACK = AT_HIT,   /**< 首个攻击类型（用于迭代） */
    AT_BITE,                /**< 撕咬 */
    AT_STING,               /**< 蛰刺 */
    AT_SPORE,               /**< 孢子喷射 */
    AT_TOUCH,               /**< 触碰 */
    AT_ENGULF,              /**< 吞噬淹没 */
    AT_CLAW,                /**< 爪击 */
    AT_PECK,                /**< 啄击 */
    AT_HEADBUTT,            /**< 头槌 */
    AT_PUNCH,               /**< 拳击 */
    AT_KICK,                /**< 踢击 */
    AT_TENTACLE_SLAP,       /**< 触手拍击 */
    AT_TAIL_SLAP,           /**< 尾击 */
    AT_GORE,                /**< 抵撞 */
    AT_CONSTRICT,           /**< 缠绕紧勒 */
    AT_TRAMPLE,             /**< 践踏 */
    AT_TRUNK_SLAP,          /**< 象鼻拍击 */
#if TAG_MAJOR_VERSION == 34
    AT_SNAP,                /**< 咬碎 */
    AT_SPLASH,              /**< 溅射 */
#endif
    AT_POUNCE,              /**< 扑击 */
#if TAG_MAJOR_VERSION == 34
    AT_REACH_STING,         /**< 远程蛰刺 */
    AT_LAST_REAL_ATTACK = AT_REACH_STING,
#else
    AT_LAST_REAL_ATTACK = AT_POUNCE,
#endif

    AT_CHERUB,              /**< 天使攻击 */
#if TAG_MAJOR_VERSION == 34
    AT_SHOOT,               /**< 射击 */
#endif
    AT_WEAP_ONLY,           /**< 仅使用武器攻击（持有近战武器时为 AT_HIT，否则 AT_NONE） */
    AT_RANDOM,              /**< 随机攻击（除 AT_SHOOT 和 AT_WEAP_ONLY 外的任意一种） */
    NUM_ATTACK_TYPES,       /**< 攻击类型总数 */
};

/** 攻击效果类型
 * @details 定义攻击的额外魔法/特殊效果。在 describe.cc 的
 *          _describe_attack_flavour() 中为每种效果添加简短描述。
 */
enum attack_flavour
{
    AF_PLAIN,               /**< 无特殊效果 */
    AF_ACID,                /**< 酸性伤害 */
    AF_BLINK,               /**< 闪烁传送 */
    AF_COLD,                /**< 冰霜伤害 */
    AF_CONFUSE,             /**< 造成混乱 */
#if TAG_MAJOR_VERSION == 34
    AF_DISEASE,             /**< 疾病效果 */
    AF_DRAIN_STR,           /**< 吸取力量 */
    AF_DRAIN_INT,           /**< 吸取智力 */
    AF_DRAIN_DEX,           /**< 吸取敏捷 */
    AF_DRAIN_STAT,          /**< 吸取属性 */
#endif
    AF_DRAIN,               /**< 吸取生命能量 */
    AF_ELEC,                /**< 电击伤害 */
    AF_FIRE,                /**< 火焰伤害 */
#if TAG_MAJOR_VERSION == 34
    AF_HUNGER,              /**< 饥饿效果 */
    AF_MUTATE,              /**< 变异效果 */
#endif
    AF_POISON_PARALYSE,     /**< 剧毒麻痹 */
    AF_POISON,              /**< 中毒效果 */
#if TAG_MAJOR_VERSION == 34
    AF_POISON_NASTY,        /**< 恶毒中毒 */
    AF_POISON_MEDIUM,       /**< 中度中毒 */
#endif
    AF_POISON_STRONG,       /**< 剧毒 */
#if TAG_MAJOR_VERSION == 34
    AF_POISON_STR,          /**< 毒力 */
    AF_POISON_INT,          /**< 毒智 */
    AF_POISON_DEX,          /**< 毒敏 */
    AF_POISON_STAT,         /**< 毒属性 */
    AF_ROT,                 /**< 腐烂 */
#endif
    AF_VAMPIRIC,            /**< 吸血 */
#if TAG_MAJOR_VERSION == 34
    AF_KLOWN,               /**< 小丑效果 */
#endif
    AF_DISTORT,             /**< 空间扭曲 */
    AF_RAGE,                /**< 激怒 */
#if TAG_MAJOR_VERSION == 34
    AF_STICKY_FLAME,        /**< 粘性火焰 */
#endif
    // 故意与其他混沌效果枚举命名不一致（通常使用 *_CHAOS），
    // 因为 AF_CHAOS 与 cygwin 上的 CHAOS 协议宏冲突。
    // 详见 3c404ee 提交说明。
    AF_CHAOTIC,             /**< 混沌效果（随机负面效果） */
    AF_STEAL,               /**< 偷窃物品 */
#if TAG_MAJOR_VERSION == 34
    AF_STEAL_FOOD,          /**< 偷窃食物 */
#endif
    AF_CRUSH,               /**< 碾压 */
    AF_REACH,               /**< 远程攻击范围 */
    AF_HOLY,                /**< 神圣伤害 */
    AF_ANTIMAGIC,           /**< 反魔法 */
    AF_PAIN,                /**< 痛苦伤害（对亡灵无伤害） */
    AF_ENSNARE,             /**< 缠绕 */
    AF_FLOOD,               /**< 洪水 */
    AF_PURE_FIRE,           /**< 纯火焰（穿透抗性） */
    AF_DRAIN_SPEED,         /**< 吸取速度 */
    AF_VULN,                /**< 降低抗性 */
#if TAG_MAJOR_VERSION == 34
    AF_PLAGUE,              /**< 瘟疫 */
#endif
    AF_REACH_STING,         /**< 远程蜇刺 */
    AF_SHADOWSTAB,          /**< 暗影背刺 */
    AF_DROWN,               /**< 溺水 */
#if TAG_MAJOR_VERSION == 34
    AF_FIREBRAND,           /**< 火焰烙印 */
#endif
    AF_CORRODE,             /**< 腐蚀 */
    AF_SCARAB,              /**< 圣甲虫效果 */
#if TAG_MAJOR_VERSION == 34
    AF_KITE,                /**< 游斗（使用长武器时后退） */
#endif
    AF_SWOOP,               /**< 俯冲（远距离时冲刺近战攻击） */
    AF_TRAMPLE,             /**< 践踏效果 */
    AF_WEAKNESS,            /**< 虚弱 */
#if TAG_MAJOR_VERSION == 34
    AF_MIASMATA,            /**< 瘴气 */
#endif
    AF_REACH_TONGUE,        /**< 舌头远程攻击 */
    AF_BLINK_WITH,          /**< 闪烁跟随 */
    AF_SEAR,                /**< 灼烧 */
    AF_BARBS,               /**< 倒刺伤害 */
    AF_SPIDER,              /**< 蜘蛛网效果 */
    AF_RIFT,                /**< 空间裂隙 */
    AF_BLOODZERK,           /**< 血怒 */
    AF_SLEEP,               /**< 睡眠 */
    AF_MINIPARA,            /**< 短暂麻痹 */
    AF_FLANK,               /**< 侧翼攻击 */
    AF_DRAG,                /**< 拖拽 */
    AF_FOUL_FLAME,          /**< 污秽火焰 */
    AF_HELL_HUNT,           /**< 地狱猎杀 */
    AF_SWARM,               /**< 虫群效果 */
    AF_ALEMBIC,             /**< 炼金效果 */
    AF_BOMBLET,             /**< 炸弹效果 */
    AF_AIRSTRIKE,           /**< 空袭 */
    AF_TRICKSTER,           /**< 诡术效果 */
    AF_REACH_CLEAVE_UGLY,   /**< 远程丑怪顺劈 */
    AF_DOOM,                /**< 厄运 */
    AF_SLIMIFY,             /**< 软泥化 */
    AF_DIM,                 /**< 暗淡/削弱 */
    AF_BURSTSHROOM,         /**< 爆裂蘑菇 */
    AF_CONTAM_WATER,        /**< 污染水体 */
};

/** 非法术召唤类型
 * @details 用于 monster::mark_summoned() 或 mgen_data::set_summoned() 的第二个参数。
 *          使用负值以避免与法术（非负值）冲突。
 */
enum mon_summon_type
{
    MON_SUMM_CLONE = -10000,        /**< 从另一怪物克隆 */
    MON_SUMM_ANIMATE,               /**< 被激活的物品/地形/物质 */
    MON_SUMM_CHAOS,                 /**< 由纯混沌构成 */
    MON_SUMM_MISCAST,               /**< 法术施法失误产生 */
    MON_SUMM_ZOT,                   /**< Zot 陷阱产生 */
    MON_SUMM_WRATH,                 /**< 神祇之怒 */
    MON_SUMM_AID,                   /**< 神祇援助 */
    MON_SUMM_SCROLL,                /**< 召唤卷轴 */
#if TAG_MAJOR_VERSION == 34
    MON_SUMM_SHADOW,                /**< 暗影陷阱 */
    MON_SUMM_LANTERN,               /**< 暗影灯笼 */
#endif
    MON_SUMM_BUTTERFLIES,           /**< 蝴蝶卷轴 */
    MON_SUMM_YRED_REAP,             /**< Yredelemnul 的收割被动 */
    MON_SUMM_WPN_REAP,              /**< 收割附魔的收割 */
    MON_SUMM_CACOPHONY,             /**< 喧哗能力 */
    MON_SUMM_THRALL,                /**< 吸血鬼奴仆 */
    MON_SUMM_HIVE,                  /**< 蜂巢形态昆虫 */
    MON_SUMM_SUN_SCARAB,            /**< 太阳圣甲虫的太阳余烬 */
    MON_SUMM_MULTIPLICITY,          /**< 多重诅咒 */
    MON_SUMM_MORTALITY,             /**< 死亡诅咒 */
    MON_SUMM_STARDUST,              /**< 星尘宝珠 */
    MON_SUMM_SPITEFUL_BLOOD,        /**< 怨血变异 */
    MON_SUMM_SPORE,                 /**< 孢子形态蘑菇 */
};

#include "mon-flags.h"

/** 怪物智能等级类型
 * @details 必须按智能递增顺序排列，用于决定怪物的行为复杂度和 AI 等级。
 */
enum mon_intel_type             // Must be in increasing intelligence order
{
    I_BRAINLESS = 0,    /**< 无脑（如史莱姆、僵尸等无意识生物） */
    I_ANIMAL,           /**< 动物智能 */
    I_HUMAN,            /**< 人类智能 */
};

/** 栖息地类型
 * @details 表示怪物可生存的地形类型，使用位组合支持多种环境。
 */
enum habitat_type
{

    HT_NONE = 0,                       /**< 无特定栖息地 */
    HT_DRY_LAND = 1 << 0,              /**< 干燥陆地 */
    HT_SHALLOW_WATER = 1 << 1,         /**< 浅水 */
    HT_DEEP_WATER = 1 << 2,            /**< 深水 */
    HT_LAVA = 1 << 3,                  /**< 熔岩 */
    HT_MALIGN_GATEWAY = 1 << 4,        /**< 邪恶传送门 */
    HT_WALLS_ONLY = 1 << 5,            /**< 仅限墙壁内 */

    HT_LAND = HT_DRY_LAND | HT_SHALLOW_WATER,                /**< 陆地（干燥+浅水） */
    HT_AMPHIBIOUS = HT_LAND | HT_DEEP_WATER,                 /**< 两栖（陆地+深水） */
    HT_WATER = HT_SHALLOW_WATER | HT_DEEP_WATER,             /**< 水域（浅水+深水） */
    HT_AMPHIBIOUS_LAVA = HT_LAND | HT_LAVA,                  /**< 两栖（陆地+熔岩） */
    HT_ELDRITCH_TENTACLE = HT_AMPHIBIOUS | HT_MALIGN_GATEWAY,/**< 异界触手 */
    // 飞行怪物可出现在除 HT_MALIGN_GATEWAY 外的所有类别
    HT_FLYER = HT_LAND | HT_WATER | HT_LAVA,                /**< 飞行（陆地+水域+熔岩） */
    HT_WALL = HT_LAND | HT_WALLS_ONLY,                      /**< 墙壁潜行者（陆地+墙壁） */
};

/** 怪物物品使用类型
 * @details 表示怪物使用物品的能力等级，顺序很重要（按使用能力递增排列）。
 */
enum mon_itemuse_type
{
    MONUSE_NOTHING,             /**< 不使用任何物品 */
    MONUSE_OPEN_DOORS,          /**< 能够开门 */
    MONUSE_STARTING_EQUIPMENT,  /**< 使用初始装备 */
    MONUSE_WEAPONS_ARMOUR,      /**< 使用武器和护甲 */

    NUM_MONUSE                  /**< 物品使用类型总数 */
};

/// 抗性数据类型
typedef uint32_t resists_t;
/// 多层抗性宏：将抗性类型乘以等级（取低 3 位）
#define mrd(res, lev) (resists_t)((res) * ((lev) & 7))

/** 怪物抗性标志
 * @details 定义怪物的各种抗性类型，使用位标志组合。
 *          注意：负能量抗性主要通过 monster::res_negative_energy() 处理。
 */
enum mon_resist_flags
{
    MR_NO_FLAGS          = 0,        /**< 无抗性（默认值） */

    // 抗性
    MR_RES_ELEC          = 1 << 0,   /**< 闪电抗性 */
    MR_RES_POISON        = 1 << 3,   /**< 毒抗性 */
    MR_RES_FIRE          = 1 << 6,   /**< 火焰抗性 */
    MR_RES_COLD          = 1 << 9,   /**< 冰霜抗性 */
    MR_RES_NEG           = 1 << 12,  /**< 负能量抗性 */
    MR_RES_MIASMA        = 1 << 15,  /**< 瘴气抗性 */
    MR_RES_CORR          = 1 << 18,  /**< 腐蚀抗性 */

    MR_LAST_MULTI,  // 必须 >= 所有多层抗性，< 任何布尔抗性，具体值不重要

    MR_RES_TORMENT       = 1 << 22,  /**< 痛苦抗性 */
    MR_RES_PETRIFY       = 1 << 23,  /**< 石化抗性 */
    MR_RES_DAMNATION     = 1 << 24,  /**< 诅咒抗性 */
#if TAG_MAJOR_VERSION == 34
    MR_OLD_RES_ACID      = 1 << 25,  /**< 旧版酸抗性 */
#else
    // unused 1 << 25,
#endif
    // unused 1 << 26,
    // unused 1 << 27,
    MR_RES_STEAM         = 1 << 28,  /**< 蒸汽抗性 */

    // 弱点
#if TAG_MAJOR_VERSION == 34
    MR_VUL_WATER         = 1 << 29,  /**< 水弱点 */
#endif
};

const mon_resist_flags ALL_MON_RESISTS[] = {
    MR_RES_ELEC,
    MR_RES_POISON,
    MR_RES_FIRE,
    MR_RES_COLD,
    MR_RES_NEG,
    MR_RES_CORR,
    MR_RES_MIASMA,
    MR_RES_TORMENT,
    MR_RES_PETRIFY,
    MR_RES_DAMNATION,
    MR_RES_STEAM,
};

/** 吼叫类型
 * @details 定义怪物的各种发声类型，用于决定怪物接近时玩家听到的提示信息。
 */
enum shout_type
{
    S_SILENT,               /**< 无声 */
    S_SHOUT,                /**< 喊叫 */
    S_BARK,                 /**< 吠叫 */
    S_HOWL,                 /**< 嗥叫 */
    S_SHOUT2,               /**< 双重喊叫（如双头食人魔） */
    S_ROAR,                 /**< 咆哮 */
    S_SCREAM,               /**< 尖叫 */
    S_BELLOW,               /**< 低吼（氂牛） */
    S_BLEAT,                /**< 咩叫（羊） */
    S_TRUMPET,              /**< 号角声（大象） */
    S_SCREECH,              /**< 尖啸 */
    S_BUZZ,                 /**< 嗡嗡声 */
    S_MOAN,                 /**< 呻吟 */
    S_GURGLE,               /**< 咯咯声 */
    S_CROAK,                /**< 呱呱声（青蛙） */
    S_GROWL,                /**< 呜噜声（熊） */
    S_HISS,                 /**< 嘶嘶声（爬行动物，轻声） */
    S_SKITTER,              /**< 窸窣声（中型及以上蛛形纲等） */
    S_FAINT_SKITTER,        /**< 轻微窸窣声（小/小型蛛形纲/昆虫，轻声） */
    S_DEMON_TAUNT,          /**< 恶魔嘲讽（万魔殿领主） */
    S_CHERUB,               // for cherubs
    S_SQUEAL,               // pigs
    S_LOUD_ROAR,            // dragons, &c. loud!
    S_RUSTLE,               // books
    S_SQUEAK,               // rats and similar
    S_CAW,                  // ravens
    S_LAUGH,                // cacodemons
    NUM_SHOUTS,         /**< 吼叫类型总数 */

    // 仅在 dat/shout.txt 中定义的吼叫音量设置
    // 仅用于随机恶魔嘲讽的动词/音量
    S_VERY_SOFT,        /**< 非常轻柔 */
    S_SOFT,             /**< 轻柔 */
    S_NORMAL_VOLUME,    /**< 正常音量 */
    S_LOUD,             /**< 响亮 */
    S_VERY_LOUD,        /**< 非常响亮 */

    NUM_LOUDNESS,       /**< 音量等级总数 */
    S_RANDOM            /**< 随机吼叫 */
};

/** 僵尸大小类型
 * @details 表示可被转化为僵尸的尸体大小。
 */
enum zombie_size_type
{
    Z_NOZOMBIE = 0,     /**< 不可制成僵尸 */
    Z_SMALL,            /**< 小型僵尸 */
    Z_BIG,              /**< 大型僵尸 */
};

/** 怪物身体形状
 * @details 在 mon-data.h 的怪物定义中为每个怪物设置。怪物的形状影响
 *          各种施法和近战攻击的消息文本。
 */
enum mon_body_shape
{
    MON_SHAPE_BUGGY,                    /**< 异常形状 */
    MON_SHAPE_HUMANOID,                 /**< 人形 */
    MON_SHAPE_FIRST_HUMANOID = MON_SHAPE_HUMANOID,
    MON_SHAPE_HUMANOID_WINGED,          /**< 带翼人形 */
    MON_SHAPE_HUMANOID_TAILED,          /**< 有尾人形 */
    MON_SHAPE_HUMANOID_WINGED_TAILED,   /**< 带翼有尾人形 */
    MON_SHAPE_CENTAUR,                  /**< 半人马形 */
    MON_SHAPE_NAGA,                     /**< 那伽蛇形 */
    MON_SHAPE_LAST_HUMANOID = MON_SHAPE_NAGA,
    // 此之前的形状至少拥有人类上半身
    MON_SHAPE_QUADRUPED,                /**< 四足兽形 */
    MON_SHAPE_QUADRUPED_TAILLESS,       /**< 四足无尾形 */
    MON_SHAPE_QUADRUPED_WINGED,         /**< 带翼四足形 */
    MON_SHAPE_BAT,                      /**< 蝙蝠形 */
    MON_SHAPE_BIRD,                     /**< 鸟形 */
    MON_SHAPE_SNAKE,                    /**< 蛇形（包括鳗鱼和虫） */
    MON_SHAPE_FISH,                     /**< 鱼形 */
    MON_SHAPE_INSECT,                   /**< 昆虫形 */
    MON_SHAPE_INSECT_WINGED,            /**< 带翼昆虫形 */
    MON_SHAPE_ARACHNID,                 /**< 蛛形纲 */
    MON_SHAPE_CENTIPEDE,                /**< 蜈蚣形 */
    MON_SHAPE_SNAIL,                    /**< 蜗牛形 */
    MON_SHAPE_PLANT,                    /**< 植物形 */
    MON_SHAPE_FUNGUS,                   /**< 真菌形 */
    MON_SHAPE_ORB,                      /**< 球体形 */
    MON_SHAPE_BLOB,                     /**< 软泥形 */
    MON_SHAPE_MISC,                     /**< 其他杂类形状 */
};
