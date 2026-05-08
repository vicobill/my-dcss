/**
 * @file god-passive.h
 * @brief 神灵被动效果系统
 * @details 定义神灵提供的各种被动能力和辅助效果，包括被动能力枚举（passive_t）
 *          以及各类神灵特有的被动功能函数，如 Ashenzari 的束缚、Gozag 的金钱、
 *          Qazlal 的风暴护盾、Dithmenos 的影子、Wu Jian 的武术等。
 */

#pragma once

#include "enum.h"
#include "wu-jian-attack-type.h"
#include "player.h"

class monster;
class dist;

/**
 * @brief 神灵被动能力枚举
 * @details 枚举所有神灵可能向信奉者提供的被动能力。
 */
enum class passive_t
{
    /// 无被动能力的占位符。
    none = 0,

    /// 神灵偏好物品被诅咒：获取术给予诅咒物品，附魔卷轴和施法失败保持诅咒状态，
    /// 鉴定允许选择部分物品解除诅咒。
    want_curses,

    /// 检测传送门的存在。
    detect_portals,

    /// 立即鉴定物品，包括怪物装备。
    identify_items,

    /// 揭示附近地牢的布局。
    scrying,

    /// 检测怪物的威胁等级。
    detect_montier,

    /// 检测物品的存在。
    detect_items,

    /// 避免探索型陷阱。
    avoid_traps,

    /// 天生拥有看到隐形生物的能力。
    sinv,

    /// 天生拥有清醒（防混乱）能力。
    clarity,

    /// 从被诅咒的装备槽获得技能加成。
    bondage_skill_boost,

    /// 将兽人转化为追随者。
    convert_orcs,

    /// 可以在水面上行走。
    water_walk,

    /// 神灵在追随者击杀邪恶生物时赐福。
    bless_followers_vs_evil,

    /// 无法被加速。
    no_haste,

    /// 移动速度变慢。
    slowed,

    /// 在魔叉奔跑路上生成的怪物减少。
    slow_orb_run,

    /// 深渊中生成的怪物减少，且深渊变形减慢。
    slow_abyss,

    /// Zot 时钟运行更慢。
    slow_zot,

    /// 属性得到提升。
    stat_boost,

    /// 中毒效果减慢。
    slow_poison,

    /// 拥有暗影区域（um天地）。
    umbra,

    /// 影子与你一起攻击。
    shadow_attacks,

    /// 影子与你一起施法。
    shadow_spells,

    /// 抑制周围的所有噪音。
    dampen_noise,

    /// 在暗影区域中无命中率惩罚，获得潜行加成。
    nightvision,

    /// 扭曲装备无副作用。
    safe_distortion,

    /// 神怒后，附近的敌人被放逐。
    wrath_banishment,

    /// 深渊中的地图腐烂减少。
    map_rot_res_abyss,

    /// 增加深渊符文刷出的几率。
    attract_abyssal_rune,

    /// 可能从死亡中拯救盟友（神圣或自然生物，在视线范围内）。
    protect_ally,

    /// 根据虔诚度有一定概率抵消致命一击。
    protect_from_harm,

    /// 有强概率抵消致命一击，但有冷却时间。
    lifesaving,

    /// 玩家周围的神圣光环，范围随虔诚度增加。
    halo,

    /// 保护盟友免受驱逐术影响，将效力减半。
    abjuration_protection,

    /// 保护盟友免受驱逐术影响，降低效力。更高的 HD 意味着更好的保护。
    abjuration_protection_hd,

    /// 击杀怪物时回复生命值。
    restore_hp,

    /// 击杀邪恶怪物时回复生命值和魔力值。
    restore_hp_mp_vs_evil,

    /// 抗突变能力随虔诚度增加。
    resist_mutation,

    /// 抗变形能力随虔诚度增加。
    resist_polymorph,

    /// 有一定概率避免地狱效果，随虔诚度增加。
    resist_hell_effects,

    /// 变形怪进入视野时发出警告。
    warn_shapeshifter,

    /// 净化突变药水（只删除突变）。
    cleanse_mut_potions,

    /// 痛苦抗性，随虔诚度变化。
    resist_torment,

    /// 死灵法术施法失败和木乃伊死亡诅咒的保护。
    miscast_protection_necromancy,

    /// 延长狂暴持续时间和避免麻痹的几率，随虔诚度变化。
    extend_berserk,

    /// 金色光环分散敌人注意力。
    gold_aura,

    /// 尸体变为金币。
    goldify_corpses,

    /// 友好植物对你友好。
    friendly_plants,

    /// 可以穿过植物行走。
    pass_through_plants,

    /// 可以透过友好植物射击。
    shoot_through_plants,

    /// 史莱姆和眼部怪物对你保持中立。
    neutral_slimes,

    /// 对史莱姆覆盖的墙壁免疫。
    slime_wall_immune,

    /// Jiyva 保护你免受腐蚀。
    resist_corrosion,

    /// Jiyva 召唤果冻保护你。
    jellies_army,

    /// Jiyva 允许果冻吃掉离开楼层和已看到物品。
    jelly_eating,

    /// 随虔诚度变化回血和回魔。
    jelly_regen,

    /// 被重击时有一定几率生成史莱姆。
    spawn_slimes_on_hit,

    /// Jiyva 让你进入史莱姆坑的隐藏宝藏。
    unlock_slime_vaults,

    /// 击杀时有几率获得魔力。
    mp_on_kill,

    /// 施放破坏性法术时更少失败。
    spells_success,

    /// 可以更远地施放破坏性法术。
    spells_range,

    /// 云不会伤害你。
    cloud_immunity,

    /// 生成元素云保护你。
    storm_shield,

    /// 减少被投射物击中的几率。
    upgraded_storm_shield,

    /// 元素攻击后对此元素获得部分抗性。
    elemental_adaptation,

    /// 敌人有时攻击失败甚至击中自己。
    aura_of_power,

    /// 对你造成伤害的敌人有时会受到负面状态效果。
    upgraded_aura_of_power,

    /// Hep 的转移效果对目标附近的敌人造成抽血。
    transfer_drain,

    /// Hep 减少你的最大生命值。
    frail,

    // TSO 阻止你进行背刺。
    no_stabbing,

    /// 武术攻击
    wu_jian_lunge,       /**< 突刺 */
    wu_jian_whirlwind,   /**< 旋风斩 */
    wu_jian_wall_jump,   /**< 蹬墙跳 */

    /// Okawaru 阻止获得任何盟友。
    no_allies,

    // 火焰抗性 (rF+)
    resist_fire,

    // Yredelemnul 收割能力
    reaping,

    // 对灵魂迷雾云免疫
    r_spectral_mist,

    // 对痛苦云雾免疫
    r_misery,
};

/**
 * @brief Ru 干扰类型枚举
 * @details 决定 Ru 神如何干扰敌人的攻击。
 */
enum ru_interference
{
    DO_NOTHING,             /**< 不采取行动 */
    DO_BLOCK_ATTACK,        /**< 阻挡攻击 */
    DO_REDIRECT_ATTACK      /**< 偏转攻击 */
};

#define DITH_SHADOW_ATTACK_KEY "dith_shadow_attack"
#define DITH_SHADOW_SPELLPOWER_KEY "dith_shadow_spellpower"
#define DITH_SHADOW_MID_KEY "dith_shadow_mid"
#define DITH_SHADOW_LAST_TARGET_KEY "dith_shadow_last_target"

/** @brief 检查某神灵是否给予指定被动能力 */
bool god_gives_passive(god_type god, passive_t passive);
/** @brief 检查玩家当前是否拥有指定被动能力 */
bool have_passive(passive_t passive);
/** @brief 检查玩家未来是否会拥有指定被动能力（考虑虔诚增长） */
bool will_have_passive(passive_t passive);
/** @brief 获取被动能力的等级 */
int rank_for_passive(passive_t passive);

/** @brief 计算 Cheibriados 的属性加成（基于虔诚度） */
int chei_stat_boost(int piety = you.piety());

/** @brief Jiyva 吃掉离开楼层的物品 */
void jiyva_eat_offlevel_items();

/** @brief Ashenzari：检查束缚状态 */
void ash_check_bondage();
/** @brief Ashenzari：鉴定背包中的所有物品 */
void ash_id_inventory();
/** @brief Ashenzari：鉴定单个物品 */
void ash_id_item(item_def& item, bool silent = true);
/** @brief Ashenzari：检测传送门 */
int ash_detect_portals(bool all);
/** @brief Ashenzari：获取怪物等级 */
monster_type ash_monster_tier(const monster *mon);
/** @brief Ashenzari：计算技能点加成 */
unsigned int ash_skill_point_boost(skill_type sk, int scaled_skill);
/** @brief Ashenzari：计算技能加成值 */
int ash_skill_boost(skill_type sk, int scale);
/** @brief Ashenzari：检查技能是否有加成 */
bool ash_has_skill_boost(skill_type sk);
/** @brief Ashenzari：天眼通效果 */
void ash_scrying();

/** @brief Gozag：将楼层金币移到顶层 */
void gozag_move_level_gold_to_top();
/** @brief Gozag：将指定位置的金币移到顶层 */
void gozag_move_gold_to_top(const coord_def p);
/** @brief Gozag：统计楼层金币总数 */
void gozag_count_level_gold();

/**
 * @brief Qazlal：盾牌防御加成
 * @param piety 虔诚度
 * @return 盾牌加成值
 */
int qazlal_sh_boost(int piety = you.piety());
/** @brief Qazlal：生成风暴云 */
void qazlal_storm_clouds();
/** @brief Qazlal：元素适应 */
void qazlal_element_adapt(beam_type flavour, int strength);

/** @brief Ru：检查是否希望偏转某怪物的攻击 */
bool does_ru_wanna_redirect(const monster &mon);
/** @brief Ru：获取攻击干扰等级 */
ru_interference get_ru_attack_interference_level();

/** @brief Dithmenos：清理玩家影子 */
void dithmenos_cleanup_player_shadow(monster* shadow);
/** @brief Dithmenos：获取玩家影子 */
monster* dithmenos_get_player_shadow();

/**
 * @brief 创建玩家影子
 * @param pos 位置
 * @param friendly 是否友好
 * @param spell_known 已知法术
 * @return 影子怪物指针
 */
monster* create_player_shadow(coord_def pos, bool friendly = true,
                              spell_type spell_known = SPELL_NO_SPELL);
/** @brief Dithmenos：影子近战攻击 */
void dithmenos_shadow_melee(actor* target);
/** @brief Dithmenos：影子射击 */
void dithmenos_shadow_shoot(const coord_def& targ, missile_type thrown_projectile = NUM_MISSILES);
/** @brief Dithmenos：影子施法 */
void dithmenos_shadow_spell(spell_type spell);

/** @brief Uskayaw：准备观众 */
void uskayaw_prepares_audience();
/** @brief Uskayaw：束缚观众 */
void uskayaw_bonds_audience();

/** @brief Wu Jian：触发蛇行攻击 */
void wu_jian_trigger_serpents_lash(bool wall_jump);
/** @brief Wu Jian：天堂之击计时 */
void wu_jian_heaven_tick();
/** @brief Wu Jian：减少天雷风暴计数 */
void wu_jian_decrement_heavenly_storm();
/** @brief Wu Jian：结束天雷风暴 */
void wu_jian_end_heavenly_storm();
/** @brief 获取蹬墙跳目标位置的怪物 */
monster *wu_jian_wall_jump_monster_at(const coord_def &pos);
/** @brief 检查蹬墙跳是否会触发攻击 */
bool wu_jian_wall_jump_triggers_attacks(const coord_def &pos);
/** @brief 蹬墙跳的效果 */
void wu_jian_wall_jump_effects();
/** @brief 检查是否具有武术动量 */
bool wu_jian_has_momentum(wu_jian_attack_type);
/** @brief 移动后触发的武术效果 */
bool wu_jian_post_move_effects(bool did_wall_jump,
                               const coord_def& initial_position,
                               bool allow_lunge = true);
/** @brief 检查移动是否触发武术攻击 */
bool wu_jian_move_triggers_attacks(coord_def new_pos);

/** @brief Makhleb：暴君强化 */
void makhleb_tyrant_buff();
/** @brief Makhleb：庆祝者血祭 */
void makhleb_celebrant_bloodrite();
/** @brief Makhleb：处刑者激活 */
void makhleb_execution_activate();
/** @brief Makhleb：检查是否触发血崩 */
bool makhleb_haemoclasm_trigger_check(const monster& victim);
