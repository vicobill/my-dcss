/**
 * @file
 * @brief 攻击系统基类。
 * @details 定义攻击系统的抽象基类 attack，包含近战和远程攻击的公共接口。
 *          处理命中判定、伤害计算、格挡、闪避、武器附魔效果等
 *          战斗核心逻辑。melee_attack 和 ranged_attack 继承此类。
 */

#pragma once

#include "artefact.h"
#include "item-prop-enum.h"
#include "item-status-flag-type.h"
#include "mon-enum.h"
#include "kill-method-type.h"
#include "pronoun-type.h"
#include "spl-util.h" // spschool type definition

// 在继承类中通用的伤害阈值定义
const int HIT_WEAK   = 7;     /**< 轻击伤害阈值 */
const int HIT_MED    = 18;    /**< 中等伤害阈值 */
const int HIT_STRONG = 36;    /**< 重击伤害阈值 */

// ---- 战斗修正常数 ----
const int BACKLIGHT_TO_HIT_BONUS = 5;          /**< 背光命中加成 */
const int UMBRA_TO_HIT_MALUS = -3;             /**< 暗影命中惩罚 */
const int CONFUSION_TO_HIT_MALUS = -5;         /**< 混乱命中惩罚 */
const int TRANSLUCENT_SKIN_TO_HIT_MALUS = -2;  /**< 半透明皮肤命中惩罚 */

const int BULLSEYE_TO_HIT_DIV = 6;             /**< 靶心命中率除数 */

const int REPEL_MISSILES_EV_BONUS = 15;        /**< 玩家偏转远程武器 EV 加成 */
const int DEFLECT_MISSILES_EV_BONUS = 24;      /**< 怪物偏转远程武器 EV 加成 */

/** 攻击系统的抽象基类 */
class attack
{
// 公共属性
public:
    // 通用攻击属性，在实例化或正常执行流程中设置
    actor   *attacker, *defender;      /**< 攻击者和防御者 */
    /** 谁对这次攻击负有道德责任？可能为 YOU_FAULTLESS 或反射远程攻击的怪物 */
    actor *responsible;

    bool    cancel_attack;             /**< 是否取消本次攻击 */
    bool    did_hit;                   /**< 是否命中 */
    bool    needs_message;             /**< 是否需要输出消息 */
    bool    attacker_visible, defender_visible; /**< 攻击者/防御者是否可见 */
    bool    perceived_attack, obvious_effect;   /**< 感知到的攻击/明显效果 */

    int     to_hit;                    /**< 命中率 */
    int     damage_done;               /**< 造成的伤害 */
    int     special_damage;            /**< 特殊伤害（TODO：计划移除） */
    int     aux_damage;                /**< 辅助攻击伤害（TODO：计划移除） */

    /** 本攻击造成的所有直接武器+附魔伤害总计（含横扫、速刀双击和辅助攻击） */
    int       total_damage_done;

    beam_type special_damage_flavour;   /**< 特殊伤害类型 */

    bool    stab_attempt;               /**< 是否尝试背刺 */
    int     stab_bonus;                 /**< 背刺加成 */

    /** 从攻击者处获取/计算的闪避值边界（为节省执行时间而缓存） */
    int             ev_margin;

    // TODO: 扩展攻击类型/攻击属性的实现，使其同时适用于玩家和怪物
    attack_type     attk_type;          /**< 攻击类型 */
    attack_flavour  attk_flavour;       /**< 攻击属性 */
    int             attk_damage;        /**< 攻击伤害基数 */

    const item_def  *weapon;            /**< 使用的武器 */
    brand_type      damage_brand;       /**< 伤害附魔类型 */
    skill_type      wpn_skill;          /**< 武器技能 */

    /** 如果武器是非随机神器，则存储其条目 */
    const unrandart_entry *unrand_entry;

    int     attacker_to_hit_penalty;    /**< 攻击者命中惩罚 */

    // 攻击消息
    string     attack_verb, verb_degree;  /**< 攻击动词和程度副词 */
    string     no_damage_message;         /**< 未造成伤害时的消息 */
    string     special_damage_message;    /**< 特殊伤害消息 */
    string     aux_attack, aux_verb;      /**< 辅助攻击和动词 */

    item_def        *defender_shield;     /**< 防御者的盾牌 */

    bool simu;                            /**< 是否为模拟模式 */

    // 可在 attack 外部编辑的参数，必须包含在 attack::copy_params_to() 中
    int          dmg_mult;        /**< 最大伤害骰的百分比倍率（0=+0%, 50=+50%等） */
    int          flat_dmg_bonus;  /**< 该次攻击的固定伤害加成（护甲减免前） */
    int          to_hit_bonus;    /**< 该次攻击的固定命中加成 */

// 公有方法
public:
    /** 构造攻击 */
    attack(actor *attk, actor *defn, actor *blame = 0);

    /** 命中率是攻击者/防御者的函数，在子类中定义 */
    virtual int calc_to_hit(bool random);
    int calc_pre_roll_to_hit(bool random);
    virtual int post_roll_to_hit_modifiers(int mhit, bool random);

    // 与其近战攻击前身完全相同
    string actor_name(const actor *a, description_level_type desc,
                      bool actor_visible);
    string actor_pronoun(const actor *a, pronoun_type ptyp, bool actor_visible);
    string anon_name(description_level_type desc);
    string anon_pronoun(pronoun_type ptyp);

    // TODO: 需重构代词/描述用法后移除
    string defender_name(bool allow_reflexive);

    void copy_params_to(attack &other) const;

    /** 直接造成伤害（通常不外部调用，但非随机神器近战效果需要） */
    int inflict_damage(int dam, beam_type flavour = NUM_BEAMS);

// 私有属性
    string aux_source;          /**< 辅助攻击来源描述 */
    kill_method_type kill_type; /**< 击杀方法类型 */

// 私有方法
protected:
    /** 初始化攻击（指定攻击序号） */
    virtual void init_attack(int attack_number);

    /* 攻击阶段 */
    virtual bool handle_phase_attempted(); /**< 阶段: 尝试攻击 */
    virtual void handle_phase_dodged() = 0; /**< 阶段: 被闪避 */
    virtual void handle_phase_blocked();    /**< 阶段: 被格挡 */
    virtual bool handle_phase_hit() = 0;    /**< 阶段: 命中 */
    virtual bool handle_phase_damaged();    /**< 阶段: 造成伤害 */
    virtual void handle_phase_killed();     /**< 阶段: 击杀 */
    virtual void handle_phase_end();        /**< 阶段: 结束 */

    /* 战斗计算 */
    virtual bool using_weapon() const = 0;   /**< 是否使用武器 */
    virtual int weapon_damage() const = 0;   /**< 武器基础伤害 */
    int adjusted_weapon_damage() const;       /**< 调整后的武器伤害 */
    virtual int get_weapon_plus();            /**< 武器加值 */
    virtual int calc_base_unarmed_damage() const; /**< 基础徒手伤害 */
    int target_debuff_count() const;          /**< 目标减益效果计数 */
    virtual int calc_mon_to_hit_base() = 0;   /**< 怪物基础命中 */
    virtual int apply_mon_damage_modifiers(int damage) = 0; /**< 怪物伤害修正 */
    int apply_rev_penalty(int damage) const;   /**< 伤害反转惩罚 */
    virtual int calc_damage();                /**< 计算伤害 */
    int lighting_effects();                   /**< 光照效果伤害 */
    int test_hit(int to_hit, int ev, bool randomise_ev); /**< 命中测试 */
    int apply_defender_ac(int damage, int damage_max = 0,
                          ac_type ac_rule = ac_type::normal) const; /**< 应用防御者护甲值 */
    /** 判定是否（部分或完全）格挡 */
    virtual bool attack_shield_blocked();
    /** 能否无视盾牌 */
    virtual bool ignores_shield()
    {
        return false;
    }
    /** 应用伤害附魔 */
    virtual bool apply_damage_brand(const char *what = nullptr);
    /** 计算元素附魔伤害 */
    void calc_elemental_brand_damage(beam_type flavour,
                                     const char *verb,
                                     const char *what = nullptr);

    /* 武器效果 */
    virtual bool check_unrand_effects() = 0; /**< 检查非随机神器效果 */

    /* 攻击效果 */
    virtual bool mons_attack_effects() = 0;  /**< 怪物攻击特殊效果 */
    void alert_defender();                     /**< 警示防御者 */
    bool distortion_affects_defender();        /**< 扭曲效果影响防御者 */
    void antimagic_affects_defender(int pow);  /**< 反魔法效果影响防御者 */
    void pain_affects_defender();              /**< 痛苦效果影响防御者 */
    brand_type random_chaos_brand();           /**< 随机混沌附魔 */
    void drain_defender();                     /**< 吸取防御者等级 */
    void drain_defender_speed();               /**< 吸取防御者速度 */
    void maybe_trigger_jinxbite();             /**< 可能触发厄运咬击 */
    void maybe_trigger_fugue_wail(const coord_def pos); /**< 可能触发遁走哀嚎 */
    void maybe_trigger_autodazzler();          /**< 可能触发自动炫目 */

    /** 典范守护玩家 */
    bool paragon_defends_player();

    /* 输出 */
    string debug_damage_number();              /**< 调试用伤害数值 */
    string evasion_margin_adverb();            /**< 闪避边界副词描述 */

    virtual void set_attack_verb(int damage) = 0; /**< 设置攻击动词 */
    virtual void announce_hit() = 0;               /**< 宣布命中 */

    void stab_message();                       /**< 背刺消息 */

    void handle_noise(const coord_def & pos);  /**< 处理噪音 */

    string atk_name(description_level_type desc); /**< 攻击者名称 */
    string def_name(description_level_type desc); /**< 防御者名称 */

    attack_flavour random_chaos_attack_flavour(); /**< 随机混沌攻击属性 */
    bool apply_poison_damage_brand();             /**< 应用毒素附魔伤害 */

    // ---- 玩家专用伤害修正 ----
    virtual int  player_apply_misc_modifiers(int damage);
    virtual int  player_apply_slaying_bonuses(int damage, bool aux);
    virtual int  player_apply_final_multipliers(int damage,
                                                bool /*aux*/ = false);
    virtual int player_apply_postac_multipliers(int damage);

    virtual void player_exercise_combat_skills(); /**< 玩家锻炼战斗技能 */

    // ---- 玩家背刺系统 ----
    virtual bool player_good_stab() = 0;           /**< 玩家是否处于良好背刺时机 */
    virtual int  player_stab_weapon_bonus(int damage); /**< 背刺武器加成 */
    virtual int  player_stab(int damage);            /**< 背刺伤害计算 */
    virtual void player_stab_check();                /**< 背刺检查 */

private:
    actor &stat_source() const; /**< 来源实体统计 */
};

/** 根据伤害值返回攻击强度的标点描述 */
string attack_strength_punctuation(int dmg);
