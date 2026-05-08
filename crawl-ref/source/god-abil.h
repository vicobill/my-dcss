/**
 * @file god-abil.h
 * @brief 神祇能力定义
 * @details 定义各神祇授予的能力相关函数、常量和键值。
 *          涵盖所有可信仰神祇的特殊能力、牺牲机制、战斗奖励等。
 **/

#pragma once

#include "ability-type.h"
#include "beh-type.h"
#include "enum.h"
#include "god-type.h"
#include "item-prop-enum.h" // brand_type
#include "los-type.h"
#include "mutation-type.h"
#include "random.h"
#include "recite-eligibility.h"
#include "recite-type.h"
#include "spl-cast.h"

class dist;

/// 可用牺牲键（Ru）
#define AVAILABLE_SAC_KEY "available_sacrifices"
/// 当前生命牺牲键
#define HEALTH_SAC_KEY "current_health_sacrifice"
/// 当前精华牺牲键
#define ESSENCE_SAC_KEY "current_essence_sacrifice"
/// 当前纯净牺牲键
#define PURITY_SAC_KEY "current_purity_sacrifice"
/// 当前奥术牺牲键
#define ARCANA_SAC_KEY "current_arcane_sacrifices"

/// Ru 牺牲进度键
#define RU_SACRIFICE_PROGRESS_KEY "ru_progress_to_next_sacrifice"
/// Ru 牺牲延迟键
#define RU_SACRIFICE_DELAY_KEY "ru_sacrifice_delay"
/// Ru 牺牲惩罚键
#define RU_SACRIFICE_PENALTY_KEY "ru_sacrifice_penalty"
/// Ru 牺牲所需经验等级
#define RU_SAC_XP_LEVELS 1

/// Okawaru 决斗目标键
#define OKAWARU_DUEL_TARGET_KEY "okawaru_duel_target"
/// Okawaru 决斗当前键
#define OKAWARU_DUEL_CURRENT_KEY "okawaru_duel_current"
/// Okawaru 决斗放弃键
#define OKAWARU_DUEL_ABANDONED_KEY "okawaru_duel_abandoned"
/// Okawaru 决斗原 HP 键
#define OKAWARU_DUEL_ORIG_HP_KEY "okawaru_duel_hp"
/// Okawaru 决斗原 MP 键
#define OKAWARU_DUEL_ORIG_MP_KEY "okawaru_duel_mp"
/// Okawaru 决斗地板物品键
#define OKAWARU_DUEL_ITEMS_KEY "okawaru_duel_floor_items"

/// Beogh 造成伤害键
#define BEOGH_DAMAGE_DONE_KEY "beogh_damage_done"
/// 兽人化等级键
#define ORCIFICATION_LEVEL_KEY "orcification_level"

/// Gozag 药水存储键（带序号）
const char * const GOZAG_POTIONS_KEY = "gozag_potions%d";
/// Gozag 价格键（带序号）
const char * const GOZAG_PRICE_KEY = "gozag_price%d";

/// Gozag 店主名称键（带序号）
const char * const GOZAG_SHOPKEEPER_NAME_KEY = "gozag_shopkeeper_%d";
/// Gozag 商店类型键（带序号）
const char * const GOZAG_SHOP_TYPE_KEY       = "gozag_shop_type_%d";
/// Gozag 商店后缀键（带序号）
const char * const GOZAG_SHOP_SUFFIX_KEY     = "gozag_shop_suffix_%d";
/// Gozag 商店费用键（带序号）
const char * const GOZAG_SHOP_COST_KEY       = "gozag_shop_cost_%d";

/// Gozag 金光灵气量键
#define GOZAG_GOLD_AURA_KEY "gozag_gold_aura_amount"
/// Gozag 金光灵气最大值
#define GOZAG_GOLD_AURA_MAX 10
/// Gozag 请求药水费用
#define GOZAG_POTION_PETITION_AMOUNT 400
/// Gozag 商店基础价格倍数
#define GOZAG_SHOP_BASE_MULTIPLIER 100
/// Gozag 商店议价倍数
#define GOZAG_SHOP_MOD_MULTIPLIER 25
/// Gozag 贿赂金额
#define GOZAG_BRIBE_AMOUNT 3000
/// Gozag 最大可贿赂度
#define GOZAG_MAX_BRIBABILITY 8
/// Gozag 最大药水数
#define GOZAG_MAX_POTIONS 3
/// Gozag 最大商店数
#define GOZAG_MAX_SHOPS 3

/// Uskayaw 观众计时器键
#define USKAYAW_AUDIENCE_TIMER "uskayaw_audience_timer"
/// Uskayaw 联结计时器键
#define USKAYAW_BOND_TIMER "uskayaw_bond_timer"
/// Uskayaw 受伤怪物计数键
#define USKAYAW_NUM_MONSTERS_HURT "uskayaw_num_monsters_hurt"
/// Uskayaw 受伤怪物值键
#define USKAYAW_MONSTER_HURT_VALUE "uskayaw_monster_hurt_value"
/// Uskayaw 自上次虔诚增益以来时间键
#define USKAYAW_AUT_SINCE_PIETY_GAIN "uskayaw_aut_since_piety_gain"

/// 武当 Heavenly Storm 量键
#define WU_JIAN_HEAVENLY_STORM_KEY "wu_jian_heavenly_storm_amount"
/// 武当 Heavenly Storm 初始值
#define WU_JIAN_HEAVENLY_STORM_INITIAL 5
/// 武当 Heavenly Storm 最大值
#define WU_JIAN_HEAVENLY_STORM_MAX 15

/// 可用诅咒键（Ashenzari）
#define AVAILABLE_CURSE_KEY "available_curses"
/// 当前诅咒知识键
#define CURSE_KNOWLEDGE_KEY "current_curse_offer"

/// Ashenzari 诅咒进度键
#define ASHENZARI_CURSE_PROGRESS_KEY "ashenzari_progress_to_next_curse"
/// Ashenzari 诅咒延迟键
#define ASHENZARI_CURSE_DELAY_KEY "ashenzari_curse_delay"
/// Ashenzari 基础虔诚值
#define ASHENZARI_BASE_PIETY 2
/// Ashenzari 虔诚缩放
#define ASHENZARI_PIETY_SCALE 168

/// Yredelemnul 火炬力量键
#define YRED_TORCH_POWER_KEY "yred_torch_power"
/// Yredelemnul 火炬使用键
#define YRED_TORCH_USED_KEY "yred_torch_used"
/// Yredelemnul 记录击杀键
#define YRED_KILLS_LOGGED_KEY "yred_souls_scoured"
/// Yredelemnul 亵渎中心键
#define YRED_BLASPHEMY_CENTER_KEY "blasphemy_center"
/// Yredelemnul 镣铐键
#define YRED_SHACKLES_KEY "shackles_bound"

/// Dithmenos Nightfall 初始持续时间键
#define NIGHTFALL_INITIAL_DUR_KEY "nightfall_initial_dur"
/// Dithmenos 提线木偶可用法术键
#define DITHMENOS_MARIONETTE_SPELLS_KEY "marionette_spells_valid"

/// Makhleb 已提供印记键
#define MAKHLEB_OFFERED_MARKS_KEY "makhleb_offered_marks"
/// Makhleb 暴行层数键
#define MAKHLEB_ATROCITY_STACKS_KEY "makhleb_atrocity_stacks"
/// Makhleb 暴行最大层数
#define MAKHLEB_ATROCITY_MAX_STACKS 3
/// Makhleb 屠杀增益键
#define MAKHLEB_SLAUGHTER_BOOST_KEY "makhleb_slaughter_slaying"
/// Makhleb 血肉熔炉受害者键
#define MAKHLEB_CRUCIBLE_VICTIM_KEY "makhleb_crucible_victim"
/// Makhleb 血肉熔炉债务键
#define MAKHLEB_CRUCIBLE_DEBT_KEY "makhleb_crucible_debt"

struct bolt;
class stack_iterator;

typedef FixedVector<int, NUM_RECITE_TYPES> recite_counts;

/** 计算顶级虔诚等级 */
int capstone_piety_rank(god_type god);
/** 判断是否可使用顶级能力 */
bool can_do_capstone_ability(god_type god);
/** 祝福武器（赋予特殊附魔和颜色） */
bool bless_weapon(god_type god, brand_type brand, colour_t colour);

// === Zin 能力 ===
/** 捐献金币获得虔诚度 */
bool zin_donate_gold();
/** 获取布道文本 */
string zin_recite_text(const int seed, const int prayertype, int step);
/** 检查是否能布道 */
bool zin_check_able_to_recite(bool quiet = false);
/** 寻找布道目标 */
vector<coord_def> find_recite_targets();
/** 检查对单个怪物布道效果 */
recite_eligibility zin_check_recite_to_single_monster(const monster *mon,
                                                  recite_counts &eligibility,
                                                  bool quiet = false);
/** 检查对周围怪物布道效果 */
int zin_check_recite_to_monsters(bool quiet = false);
/** 对单个怪物布道 */
bool zin_recite_to_single_monster(const coord_def& where);
/** 计算布道力量 */
int zin_recite_power();
/** Zin 活力术 */
bool zin_vitalisation();
/** 移除神圣体力 */
void zin_remove_divine_stamina();
/** Zin 禁锢术 */
spret zin_imprison(const coord_def& target, bool fail);
/** Zin 圣域术 */
void zin_sanctuary();

// === TSO 能力 ===
/** TSO 神圣护盾 */
void tso_divine_shield();
/** 消耗 TSO 神圣护盾充能 */
void tso_expend_divine_shield_charge();

// === Elyvilon 能力 ===
/** Elyvilon 净化 */
void elyvilon_purification();
/** Elyvilon 神圣活力 */
void elyvilon_divine_vigour();
/** 移除神圣活力 */
void elyvilon_remove_divine_vigour();

// === Vehumet 能力 ===
/** 检查 Vehumet 是否支持该法术 */
bool vehumet_supports_spell(spell_type spell);

// === Trog 能力 ===
/** 使用 Trog 之手 */
void trog_do_trogs_hand(int power);
/** 移除 Trog 之手效果 */
void trog_remove_trogs_hand();

// === Yredelemnul 能力 ===
/** 检查为何无法点燃火炬 */
string yred_cannot_light_torch_reason();
/** 点燃灵魂火炬 */
bool yred_light_the_torch();
/** 结束征服效果 */
void yred_end_conquest();
/** 获取火炬力量 */
int yred_get_torch_power();
/** 检查火炬是否已举起 */
bool yred_torch_is_raised();
/** 为火炬添加燃料（通过击杀） */
void yred_feed_torch(const monster* mons);
/** 无尽镣铐效果 */
void yred_fathomless_shackles_effect(int delay);
/** 获取束缚灵魂的 HP */
int yred_get_bound_soul_hp(monster_type mt, bool estimate_only = false);
/** 检查是否可束缚灵魂 */
bool yred_can_bind_soul(monster* mon);
/** 制造束缚灵魂 */
void yred_make_bound_soul(monster* mon, bool force_hostile = false);
/** 制造亵渎之地 */
void yred_make_blasphemy();
/** 结束亵渎效果 */
void yred_end_blasphemy();

// === Kikubaaqudgha 能力 ===
/** 赐予巅峰法术 */
bool kiku_gift_capstone_spells();

// === Fedhas 能力 ===
/** 检查怪物类别是否允许穿越 */
bool fedhas_passthrough_class(const monster_type mc);
/** 检查是否可穿越该怪物 */
bool fedhas_passthrough(const monster* target);
bool fedhas_passthrough(const monster_info* target);

// === Lugonu 能力 ===
/** 扭曲空间 */
void lugonu_bend_space();

// === Cheibriados 能力 ===
/** 时间弯曲 */
void cheibriados_time_bend(int pow);
/** 时间扭曲 */
void cheibriados_temporal_distortion();
/** 懒散伤害计算 */
int slouch_damage_for_speed(int mon_speed = 10, int mon_energy_usage = 10,
                            int jerk_num = 1, int jerk_denom = 1);
/** 懒散伤害 */
int slouch_damage(monster *victim);
/** 检查是否可懒散 */
bool is_slouchable(coord_def where);
/** Cheibriados 懒散术 */
spret cheibriados_slouch(bool fail);
/** 时间步伐 */
void cheibriados_time_step(int pow);

// === Ashenzari 能力 ===
/** 提供新的诅咒 */
void ashenzari_offer_new_curse();
/** 诅咒物品 */
bool ashenzari_curse_item();
/** 解除诅咒 */
bool ashenzari_uncurse_item();
/** 描述诅咒技能 */
string desc_curse_skills(const CrawlStoreValue& curse);
/** 诅咒缩写 */
string curse_abbr(const CrawlStoreValue& curse);
/** 诅咒名称 */
string curse_name(const CrawlStoreValue& curse);
/** 诅咒涉及技能列表 */
const vector<skill_type>& curse_skills(const CrawlStoreValue& curse);

// === Beogh 能力 ===
/** 检查是否可转化为 Beogh */
bool can_convert_to_beogh();
/** 宣布 Beogh 皈依邀请 */
void announce_beogh_conversion_offer();
/** 放过 Beogh 皈依者 */
void spare_beogh_convert();
/** 检查是否为血债兽人 */
bool mons_is_blood_for_blood_orc(const monster& mon);
/** Beogh 血债血偿 */
void beogh_blood_for_blood();
/** Beogh 血债血偿计时 */
void beogh_blood_for_blood_tick(int delay);
/** 结束 Beogh 血债血偿 */
void beogh_end_blood_for_blood();
/** Beogh 盟友治疗 */
void beogh_ally_healing();
/** Beogh 阻止离开楼层 */
bool beogh_cancel_leaving_floor();
/** 增加兽人化等级 */
void beogh_increase_orcification();

// === Dithmenos 能力 ===
/** 改变暗影外观 */
void dithmenos_change_shadow_appearance(monster& shadow, int dur);
/** 检查为何无法影行 */
string dithmenos_cannot_shadowslip_reason();
/** Dithmenos 影行 */
spret dithmenos_shadowslip(bool fail);
/** Dithmenos 夜临 */
spret dithmenos_nightfall(bool fail);
/** 检查是否为有效的提线木偶法术 */
bool valid_marionette_spell(spell_type spell);
/** 缓存提线木偶可行性 */
void dithmenos_cache_marionette_viability();
/** 检查为何无法使用提线木偶 */
string dithmenos_cannot_marionette_reason();
/** Dithmenos 提线木偶 */
spret dithmenos_marionette(monster& target, bool fail);

// === Gozag 能力 ===
/** 设置请求药水界面 */
bool gozag_setup_potion_petition(bool quiet = false);
/** 请求药水 */
bool gozag_potion_petition();
/** 获取商店价格 */
int gozag_price_for_shop(bool max = false);
/** 设置召唤商人界面 */
bool gozag_setup_call_merchant(bool quiet = false);
/** 召唤商人 */
bool gozag_call_merchant();
/** 修正 Gozag 分支类型 */
branch_type gozag_fixup_branch(branch_type branch);
/** 检查怪物类型是否可贿赂 */
int gozag_type_bribable(monster_type type);
/** 检查分支是否可贿赂 */
bool gozag_branch_bribable(branch_type branch);
/** 扣除贿赂金额 */
void gozag_deduct_bribe(branch_type br, int amount);
/** 检查贿赂分支条件 */
bool gozag_check_bribe_branch(bool quiet = false);
/** 贿赂分支 */
bool gozag_bribe_branch();

// === Qazlal 能力 ===
/** 剧变伤害骰子 */
dice_def qazlal_upheaval_damage(bool allow_random = true);
/** Qazlal 剧变 */
spret qazlal_upheaval(coord_def target, bool quiet = false,
                           bool fail = false, dist *player_target=nullptr);
/** 寻找元素目标 */
vector<coord_def> find_elemental_targets();
/** Qazlal 元素力量 */
spret qazlal_elemental_force(bool fail);
/** Qazlal 灾难区域 */
spret qazlal_disaster_area(bool fail);

// === Ru 能力 ===
/** 初始化牺牲索引 */
void init_sac_index();
/** 获取牺牲虔诚值 */
int get_sacrifice_piety(ability_type sac, bool include_skill = true);
/** Ru 提供新的牺牲 */
void ru_offer_new_sacrifices();
/** 牺牲文本 */
string ru_sac_text(ability_type sac);
/** 牺牲描述 */
string ru_sacrifice_description(ability_type sac);
/** 执行牺牲 */
bool ru_do_sacrifice(ability_type sac);
/** 拒绝牺牲 */
bool ru_reject_sacrifices(bool forced_rejection = false);
/** 重置牺牲计时器 */
void ru_reset_sacrifice_timer(bool clear_timer = false,
                              bool faith_penalty = false);
/** 检查是否会报复 */
bool will_ru_retaliate();
/** 执行报复 */
void ru_do_retribution(monster* mons, int damage);
/** 抽取力量 */
void ru_draw_out_power();
/** 力量跳跃伤害骰子 */
dice_def ru_power_leap_damage(bool allow_random = true);
/** 力量跳跃 */
bool ru_power_leap();
/** 检查格子是否有有效目标 */
int cell_has_valid_target(coord_def where);
/** 天启掷骰大小 */
int apocalypse_die_size(bool allow_random = true);
/** Ru 天启 */
bool ru_apocalypse();
/** 牺牲向量 */
string ru_sacrifice_vector(ability_type sac);

// === Uskayaw 能力 ===
/** 践踏额外伤害骰子 */
dice_def uskayaw_stomp_extra_damage(bool allow_random = true);
/** Uskayaw 践踏 */
bool uskayaw_stomp();
/** Uskayaw 线舞 */
bool uskayaw_line_pass();
/** Uskayaw 盛大终曲 */
spret uskayaw_grand_finale(bool fail);

// === Hepliaklqana 能力 ===
/** 选择先祖类型 */
bool hepliaklqana_choose_ancestor_type(int ancestor_type);
/** 理想化先祖 */
spret hepliaklqana_idealise(bool fail);
/** 传送先祖 */
spret hepliaklqana_transference(bool fail);
/** 选择先祖身份 */
void hepliaklqana_choose_identity();

// === Wu Jian 能力 ===
/** 检查理论上能否壁跳 */
bool wu_jian_can_wall_jump_in_principle(const coord_def& target);
/** 检查实际能否壁跳 */
bool wu_jian_can_wall_jump(const coord_def& target, string &error_ret);
/** 执行壁跳 */
bool wu_jian_do_wall_jump(coord_def targ);
/** 壁跳能力 */
spret wu_jian_wall_jump_ability();
/** 武当天降风暴 */
void wu_jian_heavenly_storm();

// === Okawaru 能力 ===
/** 检查决斗是否激活 */
bool okawaru_duel_active();
/** Okawaru 决斗 */
spret okawaru_duel(const coord_def& target, bool fail);
/** 决斗治疗 */
void okawaru_duel_healing();
/** 结束决斗 */
void okawaru_end_duel(bool kicked_out = false);
/** 移除英雄主义 */
void okawaru_remove_heroism();
/** 移除巧技 */
void okawaru_remove_finesse();

// === Jiyva 能力 ===
/** 寻找可软泥化的墙 */
vector<coord_def> find_slimeable_walls();
/** Jiyva 软泥魔法 */
spret jiyva_oozemancy(bool fail);
/** 结束软泥魔法 */
void jiyva_end_oozemancy();

// === Makhleb 能力 ===
/** 获取暴行层数 */
int makhleb_get_atrocity_stacks();
/** 设置毁灭之束 */
void makhleb_setup_destruction_beam(bolt& beam, int power, bool signature_only);
/** 释放毁灭 */
spret makhleb_unleash_destruction(int power, bolt& beam, bool fail);
/** 洗涤毁灭 */
spret makhleb_scouring_destruction(int power, bolt& beam, bool fail);
/** 召唤地狱仆从 */
void makhleb_infernal_servant();
/** 铭刻印记 */
void makhleb_inscribe_mark(mutation_type mark);
/** 召唤地狱军团 */
spret makhleb_infernal_legion(bool fail);
/** 地狱军团计时 */
void makhleb_infernal_legion_tick(int delay);
/** 杀戮之容器 */
void makhleb_vessel_of_slaughter();
/** 进入血肉熔炉 */
void makhleb_enter_crucible_of_flesh(int debt);
/** 处理血肉熔炉 */
void makhleb_handle_crucible_of_flesh();
/** 血肉熔炉击杀 */
void makhleb_crucible_kill(monster& victim);

/** 模拟时间流逝 */
void simulate_time_passing(int turns);
