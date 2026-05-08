/**
 * @file fight.h
 * @brief 战斗系统函数
 * @details 提供战斗相关的核心功能，包括近战攻击、背刺判定、武器技能、
 *          伤害计算、劈砍效果、命中率计算、武器延迟、以及攻击确认提示等。
 */

#pragma once

#include <list>
#include <functional>

#include "mon-enum.h"
#include "target.h"
#include "wu-jian-attack-type.h"

/**
 * @brief 背刺类型枚举
 * @details 定义玩家在何种状态下可以对怪物进行背刺攻击及其优先级。
 */
enum stab_type
{
    STAB_NO_STAB,       /**< 0：非背刺 */
    STAB_DISTRACTED,    /**< 分心状态 */
    STAB_CONFUSED,      /**< 混乱状态 */
    STAB_FLEEING,       /**< 逃跑状态 */
    STAB_INVISIBLE,     /**< 隐形状态 */
    STAB_HELD_IN_NET,   /**< 被网困住 */
    STAB_PETRIFYING,    /**< 正在石化 */
    STAB_PETRIFIED,     /**< 已石化 */
    STAB_PARALYSED,     /**< 麻痹状态 */
    STAB_SLEEPING,      /**< 睡眠状态 */
    STAB_ALLY,          /**< 友方单位 */
    STAB_BLIND,         /**< 目盲状态 */
    NUM_STABS           /**< 背刺类型总数 */
};

/**
 * @brief 怪物攻击玩家
 * @param attacker 攻击者（怪物）
 * @param defender 防御者
 * @param did_hit 可选，输出是否命中
 * @param simu 是否为模拟攻击
 * @return 是否实际命中
 */
bool mons_fight(monster* attacker, actor* defender,
                bool* did_hit = nullptr, bool simu = false);
/**
 * @brief 玩家攻击怪物
 * @param defender 防御者（怪物）
 * @param is_rampage 是否为狂暴冲锋攻击
 * @param did_hit 可选，输出是否命中
 * @param simu 是否为模拟攻击
 * @return 是否实际命中
 */
bool player_fight(monster* defender, bool is_rampage = false,
                  bool* did_hit = nullptr, bool simu = false);

/**
 * @brief 玩家尝试攻击后的处理
 * @param trigger_effects 是否触发攻击效果
 * @param maintain_statuses 是否维持状态
 * @param primary_target 主要目标
 */
void player_attempted_attack(bool trigger_effects, bool maintain_statuses = true,
                             actor* primary_target = nullptr);

/** @brief 获取光束类型的抗性类型 */
beam_type get_beam_resist_type(beam_type flavour);
/**
 * @brief 根据抗性调整伤害
 * @param defender 防御者
 * @param flavour 伤害类型
 * @param rawdamage 原始伤害
 * @return 调整后的伤害
 */
int resist_adjust_damage(const actor *defender, beam_type flavour,
                         int rawdamage);

/**
 * @brief 应用分段式护甲值（AC）减免
 * @param dam 原始伤害
 * @param ac 护甲值
 * @return 减免后的伤害
 */
int apply_chunked_AC(int dam, int ac);

/**
 * @brief 近战攻击造成混乱的几率
 * @param HD 怪物的生命骰数
 * @return 混乱几率
 */
int melee_confuse_chance(int HD);

/**
 * @brief 检查玩家是否持有了武器
 * @param attack_verb 攻击动词描述
 * @return 是否持有武器
 */
bool wielded_weapon_check(string attack_verb="");

/**
 * @brief 查找玩家对受害者的背刺类型
 * @param victim 受害怪物
 * @return 背刺类型
 */
stab_type find_player_stab_type(const monster &victim);

/** @brief 获取背刺加成的分母 */
int stab_bonus_denom(stab_type stab);

/** @brief 检查攻击者是否应劈砍到防御者身后的目标 */
bool should_cleave_into(const actor &attacker, const actor &defender);
/** @brief 检查怪物是否有远程劈砍能力 */
bool _monster_has_reachcleave(const actor &attacker);
/** @brief 强制玩家进行劈砍攻击 */
bool force_player_cleave(coord_def target);
/** @brief 检查攻击是否会触发劈砍 */
bool attack_cleaves(const actor &attacker, const item_def *weapon = nullptr);
/** @brief 检查武器是否具有劈砍属性 */
bool weapon_cleaves(const item_def &item);
/** @brief 获取武器每次挥动的命中次数 */
int weapon_hits_per_swing(const item_def &item);
/** @brief 武器是否多重命中 */
bool weapon_multihits(const item_def *item);
/**
 * @brief 获取劈砍目标列表
 * @param attacker 攻击者
 * @param def 防御者坐标
 * @param targets 输出参数，目标列表
 * @param which_attack 第几次攻击
 * @param force_cleaving 是否强制劈砍
 * @param weapon 武器指针
 * @param reach_bonus 触及范围加成
 */
void get_cleave_targets(const actor &attacker, const coord_def& def,
                        list<actor*> &targets, int which_attack = -1,
                        bool force_cleaving = false,
                        const item_def *weapon = nullptr,
                        int reach_bonus = 0);

class attack;
/** @brief 计算命中率百分比 */
int to_hit_pct(const monster_info& mi, attack &atk,
               bool melee, bool penetrating, int distance);
/** @brief 计算命中率辅助函数 */
int to_hit_pct_aux(const monster_info& mi, attack &atk);
/** @brief 计算怪物基础命中值 */
int mon_to_hit_base(int hd, bool skilled);
/** @brief 将命中值转换为命中百分比 */
int mon_to_hit_pct(int to_land, int scaled_ev);
/** @brief 计算怪物盾牌穿透值 */
int mon_shield_bypass(int hd);
/** @brief 计算怪物穿透盾牌的命中率 */
int mon_beat_sh_pct(int bypass, int scaled_sh);

/**
 * @brief 获取武器最小延迟所需的技能等级
 */
int weapon_min_delay_skill(const item_def &weapon);
/**
 * @brief 获取武器最小攻击延迟
 */
int weapon_min_delay(const item_def &weapon, bool check_speed = true);
/**
 * @brief 调整武器攻击延迟（含随机化）
 */
int weapon_adjust_delay(const item_def &weapon, int base_delay, bool random = true);

/** @brief 计算怪物武器伤害评级 */
int mons_weapon_damage_rating(const item_def &launcher);

/** @brief 检查玩家对目标使用非标准武器是否不适宜 */
bool player_unrand_bad_attempt(const item_def &weapon,
                               const actor *defender,
                               bool check_only);
bool player_unrand_bad_attempt(const item_def *weapon,
                               const item_def *offhand,
                               const actor *defender,
                               bool check_only);

/** @brief 检查非标准武器对目标是否为坏选择 */
bool player_unrand_bad_target(const item_def &weapon,
                              const actor &defender,
                              bool check_only);
bool player_unrand_bad_target(const item_def *weapon,
                              const item_def *offhand,
                              const actor &defender,
                              bool check_only);

/**
 * @brief 检查攻击是否为坏攻击（可能触发惩罚等）
 * @param mon 目标怪物
 * @param adj 输出，描述性形容词
 * @param suffix 输出，描述后缀
 * @param would_cause_penance 输出，是否会导致赎罪
 * @param attack_pos 攻击位置
 * @return 是否应避免攻击
 */
bool bad_attack(const monster *mon, string& adj, string& suffix,
                bool& would_cause_penance,
                coord_def attack_pos = coord_def(0, 0));

/**
 * @brief 停止攻击前的玩家确认提示
 * @param mon 目标怪物
 * @param beam_attack 是否为光束类攻击
 * @param beam_target 光束目标
 * @param prompted 可选，输出是否已提示
 * @param attack_pos 攻击位置
 * @param check_only 是否仅检查不提示
 * @return 是否应停止攻击
 */
bool stop_attack_prompt(const monster* mon, bool beam_attack,
                        coord_def beam_target, bool *prompted = nullptr,
                        coord_def attack_pos = coord_def(0, 0),
                        bool check_only = false);

/**
 * @brief 目标函数式停止攻击提示
 * @param hitfunc 目标函数
 * @param verb 动词
 * @param affects 受害者检查函数
 * @param prompted 是否已提示
 * @param mons 可选的特定怪物
 * @param check_only 是否仅检查
 * @param include_player 是否包括玩家
 * @return 是否应停止攻击
 */
bool stop_attack_prompt(targeter &hitfunc, const char* verb,
                        function<bool(const actor *victim)> affects = nullptr,
                        bool *prompted = nullptr,
                        const monster *mons = nullptr,
                        bool check_only = false,
                        bool include_player = false);

/** @brief 获取停止召唤的原因描述 */
string stop_summoning_reason(resists_t resists, monclass_flags_t flags);
/** @brief 停止召唤前的提示 */
bool stop_summoning_prompt(resists_t resists = MR_NO_FLAGS,
                           monclass_flags_t flags = M_NO_FLAGS,
                           string verb = "do that");

/**
 * @brief 警告不良目标
 * @param spell 法术类型
 * @param targets 目标列表
 * @param should_ignore 忽略检查函数
 * @param msg 自定义警告消息
 * @return 是否应继续
 */
bool warn_about_bad_targets(spell_type spell, vector<coord_def> targets,
                            function<bool(const monster& mon)> should_ignore = nullptr,
                            const char* msg = "Cast it anyway?");

/** @brief 警告不良目标（自定义名称版） */
bool warn_about_bad_targets(const char* source_name, vector<coord_def> targets,
                            function<bool(const monster&)> should_ignore = nullptr,
                            const char* msg = "Cast it anyway?");

/** @brief 检查两点之间是否可以够到 */
bool can_reach_attack_between(coord_def source, coord_def target, int range);
/** @brief 获取怪物的刺伤害骰子 */
dice_def spines_damage(monster_type mon);
/** @brief 弓手技能额外伤害 */
int archer_bonus_damage(int hd);

/** @brief 计算辅助攻击的命中加成 */
int aux_to_hit();

/** @brief 是否使用力量属性计算伤害 */
bool weapon_uses_strength(skill_type wpn_skill);
/** @brief 根据属性调整伤害 */
int stat_modify_damage(int base_dam, skill_type wpn_skill);
/** @brief 应用武器技能等级调整 */
int apply_weapon_skill(int base_dam, skill_type wpn_skill, bool random);
/** @brief 应用战斗技能调整 */
int apply_fighting_skill(int base_dam, bool aux, bool random);
/** @brief 投掷基础伤害加成 */
int throwing_base_damage_bonus(const item_def &projectile, bool random);
/** @brief 武器品牌对伤害的调整 */
int brand_adjust_weapon_damage(int base_dam, int brand, bool random);
/** @brief 共鸣伤害修正 */
int resonance_damage_mod(int dam, bool random);

/** @brief 空手基础伤害 */
int unarmed_base_damage(bool random);
/** @brief 空手基础伤害加成 */
int unarmed_base_damage_bonus(bool random);
