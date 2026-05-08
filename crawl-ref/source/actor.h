/**
 * @file
 * @brief 游戏实体基类——actor。
 * @details 定义游戏中所有可活动实体（玩家和怪物）的抽象基类 actor，
 *          包含位置、属性、战斗、状态效果、抗性、束缚等核心接口。
 *          玩家和怪物类分别继承此类实现具体行为。
 */

#pragma once

#include <vector>

#include "artefact-prop-type.h"
#include "beam-type.h"
#include "caught-type.h"
#include "conduct-type.h"
#include "constrict-type.h"
#include "energy-use-type.h"
#include "god-type.h"
#include "item-prop-enum.h"
#include "kill-method-type.h"
#include "mon-holy-type.h"
#include "movement-type.h"
#include "random-var.h"
#include "ouch.h"
#include "pronoun-type.h"
#include "size-part-type.h"
#include "size-type.h"
#include "stat-type.h"

using std::vector;

struct bolt;

/**
 * @brief 游戏实体的抽象基类。
 * @details 玩家和怪物的公共基类，定义所有游戏实体共有的属性、
 *          状态和能力接口。包含身份识别、移动、战斗、状态效果、
 *          抗性、视野、束缚系统等纯虚函数接口。
 */
class actor
{
public:
    virtual ~actor();

    // ---- 基础身份属性 ----
    monster_type type;      /**< 怪物类型 */
    mid_t        mid;       /**< 实体唯一标识符 */
    virtual int       mindex() const = 0;

    // ---- 类型判断与转换 ----
    virtual bool is_player() const = 0;      /**< 是否为玩家 */
    bool is_monster() const { return !is_player(); } /**< 是否为怪物 */
    virtual monster* as_monster() = 0;               /**< 转换为怪物指针 */
    virtual player* as_player() = 0;                 /**< 转换为玩家指针 */
    virtual const monster* as_monster() const = 0;
    virtual const player* as_player() const = 0;

    // ---- 阵营、生死与召唤状态 ----
    virtual kill_category kill_alignment() const = 0; /**< 击杀阵营 */
    virtual god_type  deity() const = 0;              /**< 信仰的神灵 */

    virtual bool      alive() const = 0;              /**< 是否存活 */
    virtual bool      alive_or_reviving() const = 0;

    /** 是否为召唤生物（永久召唤物返回 false） */
    virtual bool is_summoned() const = 0;
    virtual bool was_created_by(int summon_type) const = 0;
    virtual bool was_created_by(const actor& summoner,
                                int summon_type = SPELL_NO_SPELL) const = 0;

    virtual bool is_firewood() const = 0;  /**< 是否为"柴火"类无法移动的怪物 */
    virtual bool is_peripheral() const = 0;/**< 是否为附属物（如触手等） */

    // ---- 移动系统 ----
    /** 将实体移动到新位置 */
    virtual bool move_to(const coord_def& newpos, movement_type flags = MV_DEFAULT,
                         bool defer_finalisation = false) = 0;
    /** 完成移动后的最终处理 */
    virtual void finalise_movement(const actor* to_blame = nullptr) = 0;
    /** 触发移动相关的效果（足迹、噪音等） */
    void trigger_movement_effects(movement_type mvflags = MV_DEFAULT,
                                  const actor* to_blame = nullptr);
    /** 清除延期的移动 */
    void clear_deferred_move();

    // ---- 位置与瞬移 ----
    virtual void set_position(const coord_def &c);
    const coord_def& pos() const { return position; }

    virtual void self_destruct() { }

    /** 瞬移到指定位置。c 应为有效目标，瞬移失败时返回 false */
    virtual bool blink_to(const coord_def &c, bool quiet = false) = 0;

    // ---- 环境适应性 ----
    virtual bool      swimming() const = 0;               /**< 是否正在游泳 */
    virtual bool      floundering() const = 0;            /**< 是否在水中挣扎 */

    /** 实体是否具有异常出色的平衡能力 */
    virtual bool      extra_balanced() const = 0;

    // ---- 等级属性 ----
    virtual int       get_hit_dice() const = 0;           /**< 获取生命骰数 */
    virtual int       get_experience_level() const = 0;   /**< 获取经验等级 */

    // ---- 通行能力 ----
    virtual bool can_pass_through_feat(dungeon_feature_type grid) const = 0;
    virtual bool can_pass_through(int x, int y) const;
    virtual bool can_pass_through(const coord_def &c) const;
    virtual bool can_burrow() const = 0; /**< 能否挖洞通过障碍 */

    virtual bool is_habitable_feat(dungeon_feature_type actual_grid) const = 0;
    virtual bool is_habitable(const coord_def &pos) const;

    // ---- 体型 ----
    virtual size_type body_size(size_part_type psize = PSIZE_TORSO,
                                bool base = false) const = 0;

    // ---- 装备系统 ----
    /** 获取武器（指定攻击索引） */
    virtual item_def *weapon(int which_attack = -1) const = 0;
    const item_def *primary_weapon() const
    {
        return weapon(0);
    }
    virtual item_def *offhand_weapon() const { return nullptr; }
    /** 计算攻击延迟 */
    virtual random_var attack_delay(const item_def *projectile = nullptr) const = 0;
    virtual random_var melee_attack_delay() const = 0;
    virtual int has_claws(bool allow_tran = true) const = 0; /**< 爪子等级 */
    virtual item_def *shield() const = 0;        /**< 盾牌 */
    virtual item_def *offhand_item() const = 0;  /**< 副手物品 */
    virtual item_def *body_armour() const = 0;   /**< 身体护甲 */
    /** 检查是否穿戴了指定类型的物品 */
    virtual int wearing(object_class_type obj_type, int sub_type,
                        bool count_plus = 0, bool check_attuned = false) const = 0;
    /** 检查是否穿戴了指定附魔类型的物品 */
    virtual int wearing_ego(object_class_type obj_type, int ego) const = 0;
    int wearing_jewellery(int sub_type) const;    /**< 检查佩戴的珠宝 */
    /** 扫描装备中具有特定神器属性的物品 */
    virtual int scan_artefacts(artefact_prop_type which_property,
                               vector<const item_def *> *matches = nullptr) const = 0;
    /** 是否装备了指定的非随机神器 */
    virtual bool unrand_equipped(int unrand_index, bool include_melded = false) const = 0;

    virtual hands_reqd_type hands_reqd(const item_def &item,
                                       bool base = false) const;

    // ---- 名称与文本 ----
    /** 获取实体名称（带描述级别） */
    virtual string name(description_level_type type,
                        bool force_visible = false,
                        bool force_article = false) const = 0;
    /** 获取代词 */
    virtual string pronoun(pronoun_type which_pronoun,
                           bool force_visible = false) const = 0;
    virtual string conj_verb(const string &verb) const = 0;
    virtual string hand_name(bool plural, bool *can_plural = nullptr) const = 0;
    virtual string foot_name(bool plural, bool *can_plural = nullptr) const = 0;
    virtual string arm_name(bool plural, bool *can_plural = nullptr) const = 0;

    // ---- 战斗与状态 ----
    virtual bool fumbles_attack() = 0; /**< 是否攻击失误 */

    virtual void attacking(actor *other) = 0; /**< 开始攻击目标 */
    virtual bool can_go_berserk() const = 0;  /**< 能否进入狂暴 */
    virtual bool go_berserk(bool intentional, bool potion = false) = 0;
    virtual bool berserk() const = 0;         /**< 是否处于狂暴状态 */
    virtual bool can_see_invisible() const = 0; /**< 能否看见隐形 */
    virtual bool invisible() const = 0;        /**< 是否隐形 */
    virtual bool nightvision() const = 0;       /**< 是否拥有夜视能力 */
    /** 获取攻击范围（含武器加成） */
    virtual int reach_range(bool include_weapon = true) const = 0;

    // ---- 视野系统 ----
    /** 观察者是否能看到此实体（当在视野范围内时） */
    virtual bool visible_to(const actor *looker) const = 0;

    /** 给定格子是否在实体视野内 */
    virtual bool see_cell(const coord_def &c) const;
    virtual bool see_cell_no_trans(const coord_def &c) const;

    /** 实体是否能实际看到目标 */
    virtual bool can_see(const actor &target) const;

    /** 是否符合消息系统的可见性要求（通常：玩家是否知道该实体发生了什么） */
    bool observable() const;

    // ---- 物理/生物属性 ----
    virtual bool is_icy() const = 0;        /**< 是否为冰系生物 */
    virtual bool is_fiery() const = 0;       /**< 是否为火系生物 */
    virtual bool is_skeletal() const = 0;    /**< 是否为骷髅 */
    virtual bool can_mutate() const = 0;     /**< 能否变异 */
    virtual bool can_safely_mutate(bool temp = true) const = 0;
    virtual bool can_polymorph() const = 0;  /**< 能否变形 */
    virtual bool has_blood(bool temp = true) const = 0; /**< 是否有血液 */
    virtual bool has_bones(bool temp = true) const = 0; /**< 是否有骨骼 */
    virtual bool is_stationary() const = 0;  /**< 是否无法移动 */
    // ---- 状态效果 ----
    virtual bool malmutate(const actor* source, const string &reason = "") = 0;
    virtual bool polymorph(int dur) = 0;
    virtual bool doom(int amount) = 0;       /**< 施加厄运效果 */
    virtual bool drain(const actor *agent, bool quiet = false,
                       int pow = 3) = 0;     /**< 吸取等级 */
    /** 对实体造成伤害 */
    virtual int  hurt(const actor *attacker, int amount,
                      beam_type flavour = BEAM_MISSILE,
                      kill_method_type kill_type = KILLED_BY_MONSTER,
                      string source = "",
                      string aux = "",
                      bool cleanup_dead = true,
                      bool attacker_effects = true,
                      bool is_attack_damage = false) = 0;
    virtual bool heal(int amount) = 0; /**< 治疗 */
    virtual void banish(const actor *agent, const string &who = "",
                        bool force = false) = 0; /**< 放逐 */
    virtual void blink(bool ignore_stasis = false) = 0; /**< 闪烁瞬移 */
    virtual void teleport(bool right_now = false,
                          bool wizard_tele = false) = 0; /**< 传送 */
    virtual bool poison(actor *attacker, int amount = 1, bool force = false) = 0;
    virtual bool sicken(int amount) = 0; /**< 致使其生病 */
    virtual void paralyse(const actor *attacker, int strength,
                          string source = "") = 0; /**< 麻痹 */
    virtual void petrify(const actor *attacker, bool force = false) = 0; /**< 石化 */
    virtual bool fully_petrify(bool quiet = false) = 0; /**< 完全石化 */
    virtual bool vex(const actor* who, int dur, string source = "", string special_msg = "") = 0;
    virtual void slow_down(actor *attacker, int strength) = 0; /**< 减速 */
    virtual void confuse(actor *attacker, int strength) = 0;   /**< 混乱 */
    virtual void put_to_sleep(actor *attacker, int duration,
                              bool hibernate = false) = 0;     /**< 催眠 */
    virtual void weaken(const actor *attacker, int pow) = 0;  /**< 虚弱化 */
    virtual void diminish(const actor *attacker, int pow) = 0; /**< 弱化 */
    virtual bool strip_willpower(actor *attacker, int dur,
                                 bool quiet = false) = 0;      /**< 剥离意志力 */
    virtual bool drain_magic(actor *attacker, int pow) = 0;    /**< 吸取魔力 */
    virtual void daze(int duration) = 0;                       /**< 眩晕 */
    virtual void vitrify(const actor *attacker, int duration, bool quiet = false) = 0; /**< 玻璃化 */
    virtual bool floodify(const actor *attacker, int duration, const char* substance = "water") = 0; /**< 水淹 */
    // ---- 元素/环境伤害 ----
    /** 暴露于元素伤害 */
    virtual void expose_to_element(beam_type element, int strength = 0,
                                   const actor* source = nullptr,
                                   bool slow_cold_blood = true) = 0;
    virtual void splash_with_acid(actor *evildoer) = 0; /**< 泼溅酸液 */
    virtual bool corrode(const actor* source = nullptr,
                         const char* corrosion_msg = "the acid",
                         int amount = 4) = 0;            /**< 腐蚀 */
    virtual bool resists_dislodge(string /*event*/ = "") const { return false; };

    virtual bool can_hibernate(bool holi_only = false,
                               bool intrinsic_only = false) const;
    virtual bool can_sleep(bool holi_only = false) const;
    virtual int beam_resists(bolt &beam, int hurted, bool doEffects,
                             string source = "") = 0;
    virtual bool can_feel_fear(bool include_unknown) const = 0;

    // ---- 技能与属性 ----
    /** 获取指定技能的等级 */
    virtual int  skill(skill_type sk, int scale = 1, bool real = false,
                       bool temp = true) const = 0;
    int  skill_rdiv(skill_type sk, int mult = 1, int div = 1) const;

    virtual int heads() const = 0; /**< 头数 */

    virtual int stat_hp() const = 0;     /**< 当前HP */
    virtual int stat_maxhp() const = 0;  /**< 最大HP */

    virtual int stealth () const = 0;    /**< 潜行值 */

    virtual bool can_throw_large_rocks() const = 0;

    // ---- 防御属性（AC / EV / 格挡） ----
    virtual int armour_class() const = 0;     /**< 护甲值（AC） */
    virtual int gdr_perc(bool random = true) const = 0; /**< 盾牌伤害减免百分比 */
    int apply_ac(int damage, int max_damage = 0,
                 ac_type ac_rule = ac_type::normal,
                 bool for_real = true) const;
    virtual int evasion(bool ignore_temporary = false,
                        const actor *attacker = nullptr) const = 0;
    virtual bool shielded() const = 0;
    virtual int shield_block_limit() const;
    bool shield_exhausted() const;
    virtual int shield_bonus() const = 0;      /**< 盾牌格挡加成 */
    virtual int shield_bypass_ability(int tohit) const = 0; /**< 盾牌绕过命中率 */
    virtual void shield_block_succeeded(actor *attacker);
    virtual int missile_repulsion() const = 0; /**< 远程武器偏转 */

    // ---- 物种/阵营属性 ----
    virtual monster_type mons_species(bool zombie_base = false) const = 0;

    virtual mon_holy_type holiness(bool temp = true, bool incl_form = true) const = 0;
    virtual bool undead_or_demonic(bool temp = true) const = 0;
    virtual bool holy_wrath_susceptible() const;
    virtual bool is_holy() const = 0;
    // ---- 生命本质 ----
    virtual bool is_nonliving(bool temp = true, bool incl_form = true) const = 0;
    virtual bool evil() const;
    virtual int  how_chaotic(bool check_spells_god = false) const = 0;
    virtual bool is_unbreathing() const = 0;
    virtual bool is_insubstantial() const = 0;
    virtual bool is_amorphous() const = 0;

    // ---- 抗性系统 ----
    virtual int res_corr() const = 0;            /**< 腐蚀抗性 */
    virtual bool res_damnation() const = 0;      /**< 诅咒抗性 */
    virtual int res_fire() const = 0;            /**< 火焰抗性 */
    virtual int res_steam() const = 0;           /**< 蒸汽抗性 */
    virtual int res_cold() const = 0;            /**< 寒冷抗性 */
    virtual int res_elec() const = 0;            /**< 电击抗性 */
    virtual int res_poison(bool temp = true) const = 0; /**< 毒素抗性 */
    virtual bool res_miasma(bool temp = true) const = 0;/**< 瘴气抗性 */
    virtual bool res_water_drowning() const = 0; /**< 溺水免疫 */
    virtual bool res_sticky_flame() const = 0;   /**< 粘性火焰免疫 */
    virtual int res_holy_energy() const = 0;     /**< 神圣能量抗性 */
    virtual int res_foul_flame() const = 0;      /**< 邪秽火焰抗性 */
    virtual int res_negative_energy(bool intrinsic_only = false) const = 0; /**< 负能量抗性 */
    virtual bool res_torment() const = 0;        /**< 折磨免疫 */
    virtual bool res_polar_vortex() const = 0;   /**< 极地漩涡免疫 */
    virtual bool res_petrify(bool temp = true) const = 0; /**< 石化免疫 */
    virtual bool res_constrict() const = 0;      /**< 束缚免疫 */
    virtual int res_blind() const = 0;           /**< 致盲抗性 */
    int get_res(int res) const;                  /**< 获取指定抗性的净总值 */
    virtual int willpower() const = 0;           /**< 意志力 */
    virtual int check_willpower(const actor* source, int power) const;
    // ---- 特殊属性 ----
    virtual bool no_tele(bool blink = false, bool temp = true) const = 0; /**< 禁止传送 */
    virtual int inaccuracy() const;               /**< 不准确度 */
    int inaccuracy_penalty() const;               /**< 不准确惩罚 */
    virtual int slaying(bool throwing = false, bool random = true) const = 0; /**< 杀戮加成 */
    virtual bool antimagic_susceptible() const = 0; /**< 是否受反魔法影响 */

    bool has_notele_item(vector<const item_def *> *matches = nullptr) const;
    virtual bool stasis() const = 0;               /**< 时间静止 */
    virtual bool cloud_immune(bool items = true) const;  /**< 云雾免疫 */
    virtual int  angry(bool items = true) const;    /**< 愤怒（吸引仇恨） */
    virtual bool clarity(bool items = true) const;  /**< 清醒 */
    virtual bool faith(bool items = true) const;    /**< 信仰 */
    virtual int archmagi(bool items = true) const;  /**< 大法师加成 */
    virtual bool no_cast(bool items = true) const;  /**< 禁止施法 */
    virtual bool reflection(bool items = true) const;/**< 反射 */
    virtual int extra_harm(bool items = true) const; /**< 额外伤害 */
    virtual bool sunder_is_ready() const = 0;

    virtual bool rmut_from_item() const;
    virtual bool evokable_invis() const;

    // Return an int so we know whether an item is the sole source.
    virtual int equip_flight() const;
    virtual int spirit_shield(bool items = true) const;
    virtual int rampaging() const;

    virtual bool is_banished() const = 0;
    virtual bool is_web_immune() const = 0;
    virtual bool is_binding_sigil_immune() const = 0;
    virtual bool airborne() const = 0;

    virtual bool is_dragonkind() const;
    virtual int  dragon_level() const;

    // ---- 状态判定 ----
    virtual bool paralysed() const = 0;       /**< 是否麻痹 */
    virtual bool cannot_move() const = 0;     /**< 是否无法移动 */
    virtual bool cannot_act() const = 0;      /**< 是否无法行动 */
    virtual bool helpless() const = 0;        /**< 是否无助 */
    virtual bool confused() const = 0;        /**< 是否混乱 */
    virtual bool asleep() const { return false; } /**< 是否沉睡 */
    virtual bool is_silenced() const = 0;     /**< 是否被沉默 */

    // ---- 捕获/网 ----
    virtual bool caught() const = 0;          /**< 是否被捕获 */
    caught_type  caught_by() const;           /**< 被何种方式捕获 */
    virtual void struggle_against_net() = 0;  /**< 挣扎摆脱网 */
    virtual bool trap_in_web() = 0;           /**< 陷入蛛网 */
    virtual bool trap_in_net(bool real, bool quiet = false) = 0; /**< 陷入捕网 */
    virtual void stop_being_caught(bool drop_net = false) = 0; /**< 停止被捕获状态 */

    // ---- 光环/区域效果 ----
    /** 实体是否被照亮（self_halo=false时不包括自身光环） */
    virtual bool backlit(bool self_halo = true, bool temp = true) const = 0;
    virtual bool umbra() const = 0;              /**< 是否处于暗影中 */
    virtual bool haloed() const;                 /**< 是否处于任何实体的光环内 */
    virtual bool umbraed() const;                /**< 是否处于暗影区域内 */
    virtual int halo_radius() const = 0;         /**< 光环半径 */
    virtual int silence_radius() const = 0;      /**< 沉默半径 */
    virtual int demon_silence_radius() const = 0;/**< 恶魔沉默半径 */
    virtual int liquefying_radius() const = 0;   /**< 液化半径 */
    virtual int umbra_radius() const = 0;        /**< 暗影半径 */

    // ---- 过渡状态 ----
    virtual bool petrifying() const = 0;          /**< 正在石化中 */
    virtual bool petrified() const = 0;           /**< 已石化 */
    virtual bool liquefied_ground() const = 0;    /**< 地面已液化 */

    virtual void god_conduct(conduct_type /*thing_done*/, int /*level*/) { }

    virtual bool incapacitated() const
    {
        return cannot_act()
            || asleep()
            || confused()
            || caught();
    }

    virtual bool wont_attack() const = 0;
    virtual mon_attitude_type temp_attitude() const = 0;
    virtual mon_attitude_type real_attitude() const = 0;
    bool friendly() const;
    bool neutral() const;
    bool good_neutral() const;

    virtual bool has_spell(spell_type spell) const = 0;

    virtual bool     will_trigger_shaft() const;
    virtual level_id shaft_dest() const;
    virtual bool     do_shaft() = 0;

    // ---- 公共成员变量 ----
    coord_def position;                  /**< 实体当前位置 */

    CrawlHashTable props;                /**< 扩展属性表 */

    int shield_blocks;                   /**< 本轮格挡次数 */
    bool triggered_spectral;             /**< 本轮已触发灵体武器 */

    // ---- 束缚系统 ----
    mid_t constricted_by;                /**< 被谁束缚 */
    constrict_type constricted_type;     /**< 束缚类型 */
    int escape_attempts;                 /**< 逃脱尝试次数 */

    /** 被此实体束缚的所有实体的mid列表（为空时释放置为nullptr） */
    vector<mid_t> *constricting;

    // ---- 移动状态（不可序列化的易失状态） ----
    bool move_needs_finalisation;        /**< 移动是否需要完成处理 */
    coord_def last_move_pos;             /**< 上一次移动位置 */
    movement_type last_move_flags;       /**< 上一次移动标志 */

    // ---- 束缚操作 ----
    /** 开始束缚目标 */
    void start_constricting(actor &whom, constrict_type type, int duration = 0);
    /** 停止束缚指定的目标 */
    void stop_constricting(mid_t whom, bool intentional = false,
                           bool quiet = false, const string& escape_verb = "");
    /** 停止束缚所有目标 */
    void stop_constricting_all(bool intentional = false, bool quiet = false);
    /** 停止直接束缚（可选择仅限缠绕类） */
    void stop_directly_constricting_all(bool entangling_only = false);
    /** 停止被束缚状态 */
    void stop_being_constricted(bool quiet = false, const string& escape_verb = "");

    virtual bool attempt_escape() = 0; /**< 尝试逃脱束缚 */

    bool can_constrict(const actor &defender, constrict_type typ) const;
    bool has_invalid_constrictor(bool move = false) const;
    void clear_invalid_constrictions(bool move = false);
    void handle_constriction();         /**< 处理束缚伤害 */
    bool is_constricted() const;        /**< 是否被束缚 */
    bool is_constricting() const;       /**< 是否正在束缚其他实体 */
    bool is_constricting(const actor &victim) const;
    int num_constricting(constrict_type type = CONSTRICT_MELEE) const;
    virtual bool has_usable_tentacle() const = 0;
    virtual int constriction_damage(constrict_type typ) const = 0;

    /** 清除被束缚状态（注意：不会同步束缚者） */
    virtual void clear_constricted();

    // ---- 杂项 ----
    string describe_props() const;              /**< 描述扩展属性 */
    string resist_margin_phrase(int margin) const; /**< 抗性判定结果的描述短语 */

    // ---- 物理碰撞 ----
    void collide(coord_def newpos, const actor *agent, int damage);
    bool knockback(const actor &cause, int dist, int pow, string source_name,
                   coord_def source = coord_def());
    coord_def stumble_pos(coord_def targ) const;
    bool stumble_away_from(coord_def targ, string src = "");

    static const actor *ensure_valid_actor(const actor *act);
    static actor *ensure_valid_actor(actor *act);

private:
    void constriction_damage_defender(actor &defender);
    void end_constriction(mid_t whom, bool intentional, bool quiet,
                          const string& escape_verb = "");
};

bool actor_slime_wall_immune(const actor *actor);
