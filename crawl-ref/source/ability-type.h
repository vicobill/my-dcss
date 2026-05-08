#pragma once

#include "tag-version.h"

/**
 * @file ability-type.h
 * @brief DCSS 能力类型枚举定义
 * @details 定义游戏中所有可用的能力（ability），包括：
 * - 先天能力与变异（恶魔裔专有）
 * - 种族特有能力
 * - 物品激发的能力
 * - 神祇赐予的神圣能力
 * - 通用能力
 */
enum ability_type
{
    ABIL_NON_ABILITY = -1,      /**< 无能力 */
    // 先天能力与（恶魔裔）变异
    ABIL_SPIT_POISON = 1,       /**< 吐毒 */
    ABIL_GOLDEN_BREATH,         /**< 黄金吐息 */
    ABIL_GLACIAL_BREATH,        /**< 冰川吐息 */
    ABIL_BREATHE_POISON,        /**< 吐息毒液 */
    ABIL_GALVANIC_BREATH,       /**< 电流吐息 */
    ABIL_NULLIFYING_BREATH,     /**< 消解吐息 */
    ABIL_COMBUSTION_BREATH,     /**< 燃烧吐息 */
    ABIL_STEAM_BREATH,          /**< 蒸汽吐息 */
    ABIL_NOXIOUS_BREATH,        /**< 有毒吐息 */
    ABIL_CAUSTIC_BREATH,        /**< 腐蚀吐息 */
    // 其他
    ABIL_IMBUE_SERVITOR,        /**< 灌注仆从 */
    ABIL_IMPRINT_WEAPON,        /**< 印记武器 */
    // 中止持续性法术
    ABIL_END_TRANSFORMATION,    /**< 结束变身状态 */
#if TAG_MAJOR_VERSION == 34
    ABIL_STOP_SINGING,          /**< 停止吟唱（杀戮之歌） */
    ABIL_CANCEL_PPROJ,          /**< 取消投射物 */
#endif

    // 种族特有能力
    // 恶魔裔专属
    ABIL_DAMNATION,             /**< 诅咒 */
    ABIL_WORD_OF_CHAOS,        /**< 混沌之言 */
#if TAG_MAJOR_VERSION == 34
    ABIL_FLY,                  /**< 飞行 */
    ABIL_WISP_BLINK,           /**< 幽魂闪烁 */
    ABIL_STOP_FLYING,          /**< 停止飞行 */
    ABIL_MUMMY_RESTORATION,    /**< 木乃伊复原 */
#endif
    // 吸血鬼
    ABIL_BAT_SWARM,            /**< 蝙蝠群袭 */
#if TAG_MAJOR_VERSION == 34
    ABIL_EXSANGUINATE,         /**< 放血 */
    ABIL_REVIVIFY,             /**< 复活 */
    ABIL_BOTTLE_BLOOD,         /**< 装瓶血液 */
    // 深渊矮人
    ABIL_HEAL_WOUNDS,          /**< 治愈伤口 */
#endif
    // 蚁人
    ABIL_DIG,                  /**< 挖掘 */
    ABIL_SHAFT_SELF,           /**< 自我竖井 */
    // 巴蜀人
    ABIL_HOP,                  /**< 跳跃 */
#if TAG_MAJOR_VERSION == 34
    // 装甲兽
    ABIL_ROLLING_CHARGE,       /**< 翻滚冲锋 */
#endif
    // 风暴形态
    ABIL_BLINKBOLT,            /**< 闪电闪烁 */
    // 死亡形态
    ABIL_SIPHON_ESSENCE,       /**< 汲取精华 */
    // 护身符
#if TAG_MAJOR_VERSION == 34
    ABIL_BEGIN_UNTRANSFORM,    /**< 开始解除变身 */
#endif
    ABIL_MUD_BREATH,           /**< 泥泞吐息 */
    // 矿精
    ABIL_INVENT_GIZMO,         /**< 发明小装置 */
    // 淘气鬼
    ABIL_CACOPHONY,            /**< 不谐之音 */
    // 亡魂
    ABIL_ENKINDLE,             /**< 激起 */

    // 注意：此处的编号已接近 ABIL_EVOKE_BERSERK，需谨慎

    // 物品激发的能力
#if TAG_MAJOR_VERSION == 34
    ABIL_EVOKE_BERSERK = 40,   /**< 激发狂暴 */
    ABIL_MIN_EVOKE = ABIL_EVOKE_BERSERK,
    ABIL_EVOKE_TELEPORTATION,  /**< 激发传送 */
    ABIL_EVOKE_BLINK,           /**< 激发闪烁 */
#else
    ABIL_EVOKE_BLINK = 40,
#endif
    ABIL_EVOKE_TURN_INVISIBLE, /**< 激发隐形 */
#if TAG_MAJOR_VERSION == 34
    ABIL_EVOKE_TURN_VISIBLE,    /**< 激发显形 */
    ABIL_EVOKE_FLIGHT,           /**< 激发飞行 */
    ABIL_EVOKE_STOP_LEVITATING,  /**< 激发停止悬浮 */
    ABIL_EVOKE_FOG,              /**< 激发迷雾 */
    ABIL_EVOKE_TELEPORT_CONTROL,  /**< 激发控制传送 */
    ABIL_EVOKE_TWISTER,          /**< 激发旋风 */
    ABIL_EVOKE_RATSKIN,          /**< 激发鼠皮披风 */
    ABIL_EVOKE_THUNDER,           /**< 激发雷霆 */
#endif
    ABIL_EVOKE_DISPATER,         /**< 激发迪斯帕特 */
    ABIL_EVOKE_OLGREB,          /**< 激发欧格瑞伯 */

    // 神圣能力
    // 辛纳（Crawl 中的秩序之神）
#if TAG_MAJOR_VERSION == 34
    ABIL_ZIN_SUSTENANCE = 1000, /**< 辛纳：滋养 */
    ABIL_FIRST_RELIGIOUS_ABILITY = ABIL_ZIN_SUSTENANCE,
    ABIL_ZIN_RECITE,            /**< 辛纳：诵经 */
#else
    ABIL_ZIN_RECITE = 1000,
    ABIL_FIRST_RELIGIOUS_ABILITY = ABIL_ZIN_RECITE,
#endif
    ABIL_ZIN_VITALISATION,     /**< 辛纳：活力激励 */
    ABIL_ZIN_IMPRISON,         /**< 辛纳：禁锢 */
    ABIL_ZIN_SANCTUARY,        /**< 辛纳：避难所 */
#if TAG_MAJOR_VERSION == 34
    ABIL_ZIN_CURE_ALL_MUTATIONS, /**< 辛纳：治愈所有变异 */
#endif
    ABIL_ZIN_DONATE_GOLD,       /**< 辛纳：捐献金币 */
    // 神圣战斗者（TSO）
    ABIL_TSO_DIVINE_SHIELD = 1010,     /**< TSO：神圣护盾 */
    ABIL_TSO_CLEANSING_FLAME,           /**< TSO：净化之火 */
    ABIL_TSO_SUMMON_DIVINE_WARRIOR,     /**< TSO：召唤神圣战士 */
    ABIL_TSO_BLESS_WEAPON,               /**< TSO：祝福武器 */
    // 基库（Kiku，死亡之神）
#if TAG_MAJOR_VERSION == 34
    ABIL_KIKU_RECEIVE_CORPSES = 1020,   /**< 基库：接收尸体 */
#endif
    ABIL_KIKU_SIGN_OF_RUIN,             /**< 基库：毁灭标记 */
    ABIL_KIKU_BLESS_WEAPON,             /**< 基库：祝福武器 */
    ABIL_KIKU_GIFT_CAPSTONE_SPELLS,     /**< 基库：赐予终极法术 */
    ABIL_KIKU_UNEARTH_WRETCHES,         /**< 基库：挖掘贱民 */
    // 伊雷德尔穆尔（Yredelemnul，亡灵之主）
#if TAG_MAJOR_VERSION == 34
    ABIL_YRED_INJURY_MIRROR = 1030,     /**< 伊雷德尔穆尔：伤害镜像 */
    ABIL_YRED_ANIMATE_REMAINS,          /**< 伊雷德尔穆尔：唤起遗骸 */
    ABIL_YRED_RECALL_UNDEAD_HARVEST,    /**< 伊雷德尔穆尔：召回亡灵收割 */
    ABIL_YRED_ANIMATE_DEAD,             /**< 伊雷德尔穆尔：唤起死者 */
#else
    ABIL_YRED_RECALL_UNDEAD_HARVEST = 1030,
#endif
#if TAG_MAJOR_VERSION == 34
    ABIL_YRED_DRAIN_LIFE,               /**< 伊雷德尔穆尔：吸取生命 */
#endif
    ABIL_YRED_BIND_SOUL,                /**< 伊雷德尔穆尔：束缚灵魂 */
#if TAG_MAJOR_VERSION == 34
    ABIL_YRED_DARK_BARGAIN,             /**< 伊雷德尔穆尔：黑暗交易 */
#endif

    ABIL_YRED_LIGHT_THE_TORCH,          /**< 伊雷德尔穆尔：点燃火炬 */
    ABIL_YRED_HURL_TORCHLIGHT,          /**< 伊雷德尔穆尔：投掷火把 */
    ABIL_YRED_FATHOMLESS_SHACKLES,      /**< 伊雷德尔穆尔：深渊锁链 */

    // 维胡梅特（Vehumet，毁灭侍神）
    // = 1040
    // 奥卡瓦鲁（Okawaru，战争侍神）
    ABIL_OKAWARU_HEROISM = 1050,         /**< 奥卡瓦鲁：英勇 */
    ABIL_OKAWARU_FINESSE,                /**< 奥卡瓦鲁：技巧 */
    ABIL_OKAWARU_DUEL,                   /**< 奥卡瓦鲁：决斗 */
    ABIL_OKAWARU_GIFT_WEAPON,            /**< 奥卡瓦鲁：赐予武器 */
    ABIL_OKAWARU_GIFT_ARMOUR,            /**< 奥卡瓦鲁：赐予护甲 */
    // 马克莱布（Makhleb，混乱侍神）
    ABIL_MAKHLEB_DESTRUCTION = 1060,     /**< 马克莱布：毁灭 */
    ABIL_MAKHLEB_INFERNAL_SERVANT,       /**< 马克莱布：地狱仆从 */
#if TAG_MAJOR_VERSION == 34
    ABIL_MAKHLEB_MAJOR_DESTRUCTION,      /**< 马克莱布：大型毁灭 */
    ABIL_MAKHLEB_GREATER_SERVANT_OF_MAKHLEB, /**< 马克莱布：高等地狱仆从 */
#endif
    ABIL_MAKHLEB_BRAND_SELF_1,           /**< 马克莱布：自我附魔 I */
    ABIL_MAKHLEB_BRAND_SELF_2,           /**< 马克莱布：自我附魔 II */
    ABIL_MAKHLEB_BRAND_SELF_3,           /**< 马克莱布：自我附魔 III */
    ABIL_MAKHLEB_INFERNAL_LEGION,        /**< 马克莱布：地狱军团 */
    ABIL_MAKHLEB_ANNIHILATION,           /**< 马克莱布：湮灭 */
    ABIL_MAKHLEB_VESSEL_OF_SLAUGHTER,    /**< 马克莱布：杀戮之器 */
    // 西芙·穆纳（Sif Muna，魔导侍神）
    ABIL_SIF_MUNA_CHANNEL_ENERGY = 1070, /**< 西芙·穆纳：引导能量 */
    ABIL_SIF_MUNA_FORGET_SPELL,          /**< 西芙·穆纳：遗忘法术 */
#if TAG_MAJOR_VERSION == 34
    ABIL_SIF_MUNA_DIVINE_ENERGY,         /**< 西芙·穆纳：神圣能量 */
    ABIL_SIF_MUNA_STOP_DIVINE_ENERGY,   /**< 西芙·穆纳：停止神圣能量 */
#endif
    ABIL_SIF_MUNA_DIVINE_EXEGESIS,       /**< 西芙·穆纳：神圣诠释 */
    // 特洛格（Trog，怒火侍神）
    ABIL_TROG_BERSERK = 1080,            /**< 特洛格：狂暴 */
    ABIL_TROG_HAND,                      /**< 特洛格：狂暴之手 */
    ABIL_TROG_BROTHERS_IN_ARMS,          /**< 特洛格：战友 */
    // 埃莉维隆（Elyvilon，生命侍神）
#if TAG_MAJOR_VERSION == 34
    ABIL_ELYVILON_LIFESAVING = 1090,    /**< 埃莉维隆：救命 */
    ABIL_ELYVILON_LESSER_HEALING,       /**< 埃莉维隆：次级治疗 */
    ABIL_ELYVILON_LESSER_HEALING_OTHERS, /**< 埃莉维隆：次级治疗他人 */
    ABIL_ELYVILON_PURIFICATION,         /**< 埃莉维隆：净化 */
#else
    ABIL_ELYVILON_PURIFICATION = 1090,
#endif
    ABIL_ELYVILON_HEAL_SELF,             /**< 埃莉维隆：自我治疗 */
    ABIL_ELYVILON_HEAL_OTHER,            /**< 埃莉维隆：治疗他人 */
    ABIL_ELYVILON_DIVINE_VIGOUR,         /**< 埃莉维隆：神圣活力 */
    // 卢戈努（Lugonu，虚空侍神）
    ABIL_LUGONU_ABYSS_EXIT = 1100,       /**< 卢戈努：离开深渊 */
#if TAG_MAJOR_VERSION == 34
    ABIL_LUGONU_BEND_SPACE,              /**< 卢戈努：弯曲空间 */
#endif
    ABIL_LUGONU_BANISH,                  /**< 卢戈努：放逐 */
    ABIL_LUGONU_CORRUPT,                 /**< 卢戈努：腐化 */
    ABIL_LUGONU_ABYSS_ENTER,             /**< 卢戈努：进入深渊 */
    ABIL_LUGONU_BLESS_WEAPON,            /**< 卢戈努：祝福武器 */
    // 尼米莱克斯（Nemelex，命运侍神）
#if TAG_MAJOR_VERSION == 34
    ABIL_NEMELEX_DRAW_ONE = 1110,        /**< 尼米莱克斯：抽取一张 */
    ABIL_NEMELEX_PEEK_TWO,               /**< 尼米莱克斯：偷看两张 */
#endif
    ABIL_NEMELEX_TRIPLE_DRAW = 1112,     /**< 尼米莱克斯：抽取三张 */
    ABIL_NEMELEX_DEAL_FOUR,              /**< 尼米莱克斯：发牌四张 */
    ABIL_NEMELEX_STACK_FIVE,             /**< 尼米莱克斯：堆叠五张 */

    ABIL_NEMELEX_DRAW_STACK,             /**< 尼米莱克斯：抽取堆叠 */
    ABIL_NEMELEX_DRAW_ESCAPE,             /**< 尼米莱克斯：抽取逃生 */
        ABIL_NEMELEX_FIRST_DECK = ABIL_NEMELEX_DRAW_ESCAPE,
    ABIL_NEMELEX_DRAW_DESTRUCTION,       /**< 尼米莱克斯：抽取毁灭 */
    ABIL_NEMELEX_DRAW_SUMMONING,         /**< 尼米莱克斯：抽取召唤 */
        ABIL_NEMELEX_LAST_DECK = ABIL_NEMELEX_DRAW_SUMMONING,
    // 贝格（Bhegh，半兽人之神）
    ABIL_BEOGH_SMITING = 1120,            /**< 贝格：神罚 */
    ABIL_BEOGH_RECALL_APOSTLES,          /**< 贝格：召回使徒 */
#if TAG_MAJOR_VERSION == 34
    ABIL_BEOGH_GIFT_ITEM,                /**< 贝格：赐予物品 */
    ABIL_BEOGH_RESURRECTION,             /**< 贝格：复活 */
#endif
    ABIL_BEOGH_RECRUIT_APOSTLE,          /**< 贝格：招募使徒 */
    ABIL_BEOGH_DISMISS_APOSTLE_1,        /**< 贝格：解散使徒 1 */
    ABIL_BEOGH_DISMISS_APOSTLE_2,        /**< 贝格：解散使徒 2 */
    ABIL_BEOGH_DISMISS_APOSTLE_3,        /**< 贝格：解散使徒 3 */
    ABIL_BEOGH_BLOOD_FOR_BLOOD,          /**< 贝格：以血还血 */
    // 吉瓦（Jiyva，变形侍神）
#if TAG_MAJOR_VERSION == 34
    ABIL_JIYVA_CALL_JELLY = 1130,        /**< 吉瓦：召唤胶体 */
    ABIL_JIYVA_JELLY_PARALYSE,           /**< 吉瓦：胶体麻痹 */
    ABIL_JIYVA_SLIMIFY,                  /**< 吉瓦：软泥化 */
#else
    ABIL_JIYVA_SLIMIFY = 1130,
#endif
#if TAG_MAJOR_VERSION == 34
    ABIL_JIYVA_CURE_BAD_MUTATION,        /**< 吉瓦：治愈恶性变异 */
#endif
    ABIL_JIYVA_OOZEMANCY,                /**< 吉瓦：软泥术 */
    // 费德哈斯（Fedhas，自然侍神）
    ABIL_FEDHAS_WALL_OF_BRIARS = 1140,   /**< 费德哈斯：荆棘之墙 */
    ABIL_FEDHAS_GROW_BALLISTOMYCETE,     /**< 费德哈斯：生成毒菌 */
    ABIL_FEDHAS_OVERGROW,                /**< 费德哈斯：过度生长 */
    ABIL_FEDHAS_GROW_OKLOB,              /**< 费德哈斯：生成菇类 */
    // 切布里阿多斯（Cheibriados，时间侍神）
    ABIL_CHEIBRIADOS_TIME_STEP = 1151,   /**< 切布里阿多斯：时间步进 */
    ABIL_CHEIBRIADOS_TIME_BEND,          /**< 切布里阿多斯：时间弯曲 */
    ABIL_CHEIBRIADOS_SLOUCH,             /**< 切布里阿多斯：懈怠 */
    ABIL_CHEIBRIADOS_DISTORTION,         /**< 切布里阿多斯：扭曲 */
    // 阿申扎里（Ashenzari，预知侍神）
#if TAG_MAJOR_VERSION == 34
    ABIL_ASHENZARI_SCRYING = 1160,       /**< 阿申扎里：透视 */
    ABIL_ASHENZARI_TRANSFER_KNOWLEDGE,  /**< 阿申扎里：传授知识 */
    ABIL_ASHENZARI_END_TRANSFER,         /**< 阿申扎里：结束传授 */
    ABIL_ASHENZARI_CURSE,                /**< 阿申扎里：诅咒 */
#else
    ABIL_ASHENZARI_CURSE = 1160,
#endif
    ABIL_ASHENZARI_UNCURSE,              /**< 阿申扎里：解除诅咒 */
    // 迪特梅诺斯（Dithmenos，暗影侍神）
    ABIL_DITHMENOS_SHADOWSLIP = 1170,    /**< 迪特梅诺斯：暗影滑移 */
    ABIL_DITHMENOS_PRIMORDIAL_NIGHTFALL, /**< 迪特梅诺斯：原初夜幕 */
    ABIL_DITHMENOS_APHOTIC_MARIONETTE,   /**< 迪特梅诺斯：无光傀儡 */
    // 戈扎格（Gozag，商业侍神）
    ABIL_GOZAG_POTION_PETITION = 1180,   /**< 戈扎格：药水请愿 */
    ABIL_GOZAG_CALL_MERCHANT,            /**< 戈扎格：召唤商人 */
    ABIL_GOZAG_BRIBE_BRANCH,             /**< 戈扎格：贿赂分支 */
    // 卡兹拉尔（Qazlal，元素侍神）
    ABIL_QAZLAL_UPHEAVAL = 1190,         /**< 卡兹拉尔：地动 */
    ABIL_QAZLAL_ELEMENTAL_FORCE,         /**< 卡兹拉尔：元素之力 */
    ABIL_QAZLAL_DISASTER_AREA,           /**< 卡兹拉尔：灾难区域 */
    // 鲁（Ru，牺牲侍神）
    ABIL_RU_DRAW_OUT_POWER = 1200,       /**< 鲁：释放力量 */
    ABIL_RU_POWER_LEAP,                  /**< 鲁：力量跳跃 */
    ABIL_RU_APOCALYPSE,                  /**< 鲁：天启 */

    ABIL_RU_SACRIFICE_PURITY,            /**< 鲁：牺牲纯洁 */
        ABIL_FIRST_SACRIFICE = ABIL_RU_SACRIFICE_PURITY,
    ABIL_RU_SACRIFICE_WORDS,             /**< 鲁：牺牲言语 */
    ABIL_RU_SACRIFICE_DRINK,             /**< 鲁：牺牲饮食 */
    ABIL_RU_SACRIFICE_ESSENCE,           /**< 鲁：牺牲精华 */
    ABIL_RU_SACRIFICE_HEALTH,            /**< 鲁：牺牲生命 */
    ABIL_RU_SACRIFICE_STEALTH,           /**< 鲁：牺牲隐匿 */
    ABIL_RU_SACRIFICE_ARTIFICE,           /**< 鲁：牺牲技艺 */
    ABIL_RU_SACRIFICE_LOVE,              /**< 鲁：牺牲爱情 */
    ABIL_RU_SACRIFICE_COURAGE,           /**< 鲁：牺牲勇气 */
    ABIL_RU_SACRIFICE_ARCANA,            /**< 鲁：牺牲奥术 */
    ABIL_RU_SACRIFICE_NIMBLENESS,        /**< 鲁：牺牲敏捷 */
    ABIL_RU_SACRIFICE_DURABILITY,        /**< 鲁：牺牲耐力 */
    ABIL_RU_SACRIFICE_HAND,              /**< 鲁：牺牲双手 */
    ABIL_RU_SACRIFICE_EXPERIENCE,        /**< 鲁：牺牲经验 */
    ABIL_RU_SACRIFICE_SKILL,             /**< 鲁：牺牲技能 */
    ABIL_RU_SACRIFICE_EYE,               /**< 鲁：牺牲双眼 */
    ABIL_RU_SACRIFICE_RESISTANCE,        /**< 鲁：牺牲抗性 */
    ABIL_RU_SACRIFICE_FORMS,             /**< 鲁：牺牲形态 */
        ABIL_FINAL_SACRIFICE = ABIL_RU_SACRIFICE_FORMS,
    ABIL_RU_REJECT_SACRIFICES,           /**< 鲁：拒绝牺牲 */

#if TAG_MAJOR_VERSION == 34
    // 帕克拉斯（Pakellas，装置侍神）
    ABIL_PAKELLAS_DEVICE_SURGE = 1230,   /**< 帕克拉斯：装置激涌 */
    ABIL_PAKELLAS_QUICK_CHARGE,          /**< 帕克拉斯：快速充能 */
    ABIL_PAKELLAS_SUPERCHARGE,           /**< 帕克拉斯：超充能 */
#endif

    // 乌斯卡尤（Uskayaw，舞蹈侍神）
    ABIL_USKAYAW_STOMP = 1240,           /**< 乌斯卡尤：跺脚 */
    ABIL_USKAYAW_LINE_PASS,              /**< 乌斯卡尤：横排穿行 */
    ABIL_USKAYAW_GRAND_FINALE,           /**< 乌斯卡尤：终章 */

    // 赫普利亚克纳（Hepliaklqana，记忆侍神）
    ABIL_HEPLIAKLQANA_RECALL = 1250,     /**< 赫普利亚克纳：回忆 */
    ABIL_HEPLIAKLQANA_IDEALISE,          /**< 赫普利亚克纳：理想化 */
    ABIL_HEPLIAKLQANA_TRANSFERENCE,       /**< 赫普利亚克纳：转移 */

    ABIL_HEPLIAKLQANA_TYPE_KNIGHT,        /**< 赫普利亚克纳：骑士类型 */
        ABIL_HEPLIAKLQANA_FIRST_TYPE = ABIL_HEPLIAKLQANA_TYPE_KNIGHT,
    ABIL_HEPLIAKLQANA_TYPE_BATTLEMAGE,   /**< 赫普利亚克纳：战斗法师类型 */
    ABIL_HEPLIAKLQANA_TYPE_HEXER,        /**< 赫普利亚克纳：咒术师类型 */
        ABIL_HEPLIAKLQANA_LAST_TYPE = ABIL_HEPLIAKLQANA_TYPE_HEXER,

    ABIL_HEPLIAKLQANA_IDENTITY,           /**< 赫普利亚克纳：身份认同 */

#if TAG_MAJOR_VERSION == 34
    ABIL_HEPLIAKLQANA_KNIGHT_REACHING,   /**< 赫普利亚克纳：骑士穿刺 */
    ABIL_HEPLIAKLQANA_KNIGHT_CLEAVING,   /**< 赫普利亚克纳：骑士横劈 */
    ABIL_HEPLIAKLQANA_BATTLEMAGE_FORCE_LANCE, /**< 赫普利亚克纳：战斗法师之力长枪 */
    ABIL_HEPLIAKLQANA_BATTLEMAGE_MAGMA,  /**< 赫普利亚克纳：战斗法师岩浆 */
    ABIL_HEPLIAKLQANA_HEXER_MASS_CONFUSION, /**< 赫普利亚克纳：咒术师大混乱 */
    ABIL_HEPLIAKLQANA_HEXER_ENGLACIATION, /**< 赫普利亚克纳：咒术师冰封 */
#endif

    // 吴健（Wu Jian，武技侍神）
    ABIL_WU_JIAN_SERPENTS_LASH = 1280,   /**< 吴健：蛇鞭 */
    ABIL_WU_JIAN_HEAVENLY_STORM,          /**< 吴健：天降风暴 */
#if TAG_MAJOR_VERSION == 34
    ABIL_WU_JIAN_LUNGE,                  /**< 吴健：突刺 */
    ABIL_WU_JIAN_WHIRLWIND,              /**< 吴健：旋风斩 */
#endif
    ABIL_WU_JIAN_WALLJUMP,               /**< 吴健：蹬墙跳 */

    // 伊格尼斯（Ignis，火焰侍神）
#if TAG_MAJOR_VERSION == 34
    ABIL_IGNIS_SEA_OF_FIRE = 1300,       /**< 伊格尼斯：火海 */
    ABIL_IGNIS_FOXFIRE,                  /**< 伊格尼斯：狐火 */
    ABIL_IGNIS_RISING_FLAME,             /**< 伊格尼斯：升焰 */
    ABIL_IGNIS_FIERY_ARMOUR,             /**< 伊格尼斯：焰之护甲 */
#else
    ABIL_IGNIS_FIERY_ARMOUR = 1300,      /**< 伊格尼斯：焰之护甲 */
    ABIL_IGNIS_FOXFIRE,                  /**< 伊格尼斯：狐火 */
    ABIL_IGNIS_RISING_FLAME,             /**< 伊格尼斯：升焰 */
#endif

#if TAG_MAJOR_VERSION == 34
    ABIL_STOP_RECALL = 1500,              /**< 停止召回 */
    ABIL_LAST_RELIGIOUS_ABILITY = ABIL_STOP_RECALL,
#else
    ABIL_LAST_RELIGIOUS_ABILITY = ABIL_IGNIS_RISING_FLAME,
#endif

    // 通用神圣（伪）能力
    ABIL_RENOUNCE_RELIGION,              /**< 放弃信仰 */
    ABIL_CONVERT_TO_BEOGH,               /**< 改信贝格 */

    ABIL_SPIDER_JUMP,                     /**< 蜘蛛跳跃 */
    ABIL_WATERY_GRAVE,                   /**< 水下坟墓 */
    ABIL_BESTIAL_TAKEDOWN,               /**< 野兽击倒 */
    ABIL_BREATHE_RUST,                   /**< 吐息锈蚀 */

#ifdef WIZARD
    ABIL_WIZ_BUILD_TERRAIN = 10000,      /**< 巫师：建造地形 */
    ABIL_FIRST_WIZ = ABIL_WIZ_BUILD_TERRAIN,
    ABIL_WIZ_SET_TERRAIN,                /**< 巫师：设置地形 */
    ABIL_WIZ_CLEAR_TERRAIN,              /**< 巫师：清除地形 */
#endif
    NUM_ABILITIES
};
