/**
 * @file
 * @brief 远程攻击与射线系统。
 * @details 定义游戏中的射线（bolt）结构体，用于表示各种远程攻击效果（投射物、
 *          法术射线、爆炸、光束等）。包含射线追踪、目标选择、爆炸效果、
 *          附魔效果等核心机制。同时也定义了 tracer 相关类用于追踪和
 *          预览射线效果。
**/

#pragma once

#include <vector>

#include "ac-type.h"
#include "beam-type.h"
#include "enchant-type.h"
#include "externs.h"
#include "killer-type.h"
#include "mon-ai-action.h"
#include "mon-attitude-type.h"
#include "random.h"
#include "ray.h"
#include "spl-cast.h"
#include "zap-type.h"

using std::string;

/** 待处理敌对传送的源实体 mid（可以是玩家，如果由传送症引起） */
#define TELEPORTITIS_SOURCE "TELEPORTITIS_SOURCE"

using std::vector;

/** 所有射线通过从剩余射程中减去此值来停止 */
#define BEAM_STOP       1000

class monster;
class ranged_attack;

/** 怪物抵抗结果类型 */
enum mon_resist_type
{
    MON_RESIST,                 /**< 怪物抵抗了效果 */
    MON_UNAFFECTED,             /**< 怪物不受影响 */
    MON_AFFECTED,               /**< 怪物受到影响 */
    MON_OTHER,                  /**< 怪物未受影响，但出于其他原因 */
};

class dist;

/** 爆炸效果映射表（19x19 网格） */
typedef FixedArray<int, 19, 19> explosion_map;

/** 追踪器信息，记录追踪过程中"命中"次数和影响的总等级/生命骰 */
struct tracer_info
{
    int count;                         /**< 命中的次数 */
    int power;                         /**< 影响的总等级/生命骰 */

    tracer_info();
    void reset();                      /**< 重置统计 */
};

struct bolt;

/** 射线追踪器的抽象基类 */
struct beam_tracer
{
    /** 此追踪器是否在收集警告以提示玩家？ */
    virtual bool is_collecting_warnings() noexcept { return false; }
    /** 追踪器是否命中了值得关注的敌人？
     *  仅当 is_collecting_warnings 返回 true 时才需精确 */
    virtual bool has_hit_foe() noexcept { return false; }
    /** 如果目标之后有友好怪物，射线是否应在目标处停止？ */
    virtual bool should_stop() noexcept { return false; }
    /** 玩家被此追踪器命中的次数 */
    virtual int player_hit_count() noexcept { return 0; }

    /** 当有意义的目标受到影响时调用 */
    virtual void actor_affected(bool friendly_fire, int power)
    {
        UNUSED(friendly_fire, power);
    }

    virtual void player_hit(bool was_friendly = true)
    {
        UNUSED(was_friendly);
    }
    virtual void monster_hit(const bolt& bolt, const monster& mon)
    {
        UNUSED(bolt, mon);
    }
};

/**
 * 施法时使用的追踪器，用于检查是否应中止法术。
 * 记录不良攻击目标、魅力目标、神祇厌恶目标等。
 */
struct player_beam_tracer : beam_tracer
{
    /** 不良攻击目标信息 */
    struct bad_target
    {
        const monster* mon;     /**< 目标怪物 */
        string adj;             /**< 形容词描述 */
        string suffix;          /**< 后缀描述 */
        bool penance;           /**< 是否会导致神罚 */
    };
    vector<bad_target> bad_attack_targets;  /**< 不良攻击目标列表 */
    const monster* bad_charm_target = nullptr;  /**< 不良魅惑目标 */
    const monster* god_hated_target = nullptr;  /**< 神祇厌恶目标 */
    int hit_self_count = 0;     /**< 击中自己的次数 */
    int foe_count = 0;          /**< 敌人计数 */

    player_beam_tracer() {}

    bool is_collecting_warnings() noexcept override
    {
        return true;
    }

    bool has_hit_foe() noexcept override;
    bool should_stop() noexcept override;
    void actor_affected(bool friendly_fire, int power) noexcept override;
    void player_hit(bool was_friendly) noexcept override;
    void monster_hit(const bolt& bolt, const monster& mon) override;
    bool has_any_warnings() noexcept;
};

/**
 * 用于检查施法是否可能有用（AI 目标选择追踪器）。
 * 记录对敌人和友方的影响，供怪物 AI 决策用。
 */
struct targeting_tracer : beam_tracer
{
    tracer_info foe_info;
    tracer_info friend_info;
    bool abort_for_player = false;
    int hurt_player_count = 0;

    targeting_tracer() {}

    bool has_hit_foe() noexcept override;
    void actor_affected(bool friendly_fire, int power) noexcept override;
    void player_hit(bool was_friendly) noexcept override;
    int player_hit_count() noexcept override;

    ai_action::goodness good_to_fire(int foe_ratio) const;
};

/**
 * @brief 射线/投射物结构体。
 * @details 游戏中所有远程攻击效果的核心数据结构，
 *          包括物理投射物、法术射线、爆炸、光束和附魔效果。
 *          包含输入参数、输出结果和内部使用状态。
 */
struct bolt
{
    bolt();

    // ---- 输入参数（由调用者设置） ----
    /** 来源法术（对非法术射线保持 SPELL_NO_SPELL） */
    spell_type  origin_spell = SPELL_NO_SPELL;
    int         range = -2;             /**< 射程 */
    char32_t    glyph = '*';            /**< 投射物图形字符 */
    colour_t    colour = BLACK;         /**< 颜色 */
    beam_type   flavour = BEAM_MAGIC;   /**< 射线类型 */
    /** 真实射线类型（对随机关卡和混沌射线保持不变，flavour 会变化） */
    beam_type   real_flavour = BEAM_MAGIC;
    bool        drop_item = false;      /**< 完成后是否掉落物品 */
    coord_def   source = {0,0};         /**< 射线起点 */
    coord_def   target = {0,0};         /**< 预定目标点 */
    dice_def    damage = dice_def(0,0); /**< 伤害骰子 */
    int         ench_power = 0, hit = 0;/**< 附魔强度 / 命中率 */
    killer_type thrower = KILL_NON_ACTOR; /**< 投掷者类型 */
    int         ex_size = 0;            /**< 爆炸半径（0 表示不爆炸） */

    /** 源实体的 mid（如果不是来自玩家或怪物则保持 MID_NOBODY） */
    mid_t       source_id = MID_NOBODY;
    /** 源名称（当与 agent->name() 不同或实体提前死亡时使用） */
    string source_name = "";
    string name = "";                   /**< 射线名称 */
    string short_name = "";             /**< 射线简称 */
    /** 命中时使用的动词（未设置时爆炸/云雾用"engulfs"，其他用"hits"） */
    string hit_verb = "";
    int    loudness = 0;                /**< 命中或爆炸时的噪音等级 */
    /** 对视野外的被命中怪物给予玩家的消息 */
    string hit_noise_msg = "";
    /** 对视野外的爆炸给予玩家的消息 */
    string explode_noise_msg = "";
    /** 射线能否穿透目标并命中其后的另一个目标 */
    bool   pierce = false;
    bool   is_explosion = false;       /**< 是否为爆炸 */
    bool   is_death_effect = false;    /**< 是否为死亡效果（如真菌孢子弹） */
    bool   aimed_at_spot = false;      /**< 瞄准指定坐标，不应跨越 */
    bool   stop_at_allies = false;     /**< 是否应在到达盟友前自动停止
                                        *   （或会触怒神祇的中立者） */
    bool   safe_to_user = false;
    string aux_source = "";            /**< KILL_NON_ACTOR 射线的来源描述 */

    bool   affects_nothing = false;    /**< 不应影响怪物或地形 */

    bool   effect_known = true;        /**< 我们是否知道会发生此效果 */
    bool   effect_wanton = false;      /**< 我们能否猜到会发生此效果 */

    bool   no_saving_throw = false;   /**< 是否忽略本应进行的豁免检定 */
    int    draw_delay = 15;           /**< 绘制射线时的延迟 */
    int    explode_delay = 50;        /**< 绘制爆炸时的延迟 */
    /** 逐格强制重绘（不适用于爆炸）。TODO: 为何 draw_delay == 0 不能实现此行为？ */
    bool   redraw_per_cell = true;

    /** 用于以与射线本身不同的类型/伤害等进行特殊爆炸 */
    bolt*  special_explosion = nullptr;
    /** 是否绘制动画 */
    bool   animate;
    /** 防御者护甲值对伤害的影响方式 */
    ac_type ac_rule = ac_type::normal;
#ifdef DEBUG_DIAGNOSTICS
    bool   quiet_debug = false;    /**< 禁用调试信息输出 */
#endif

    // ---- 输出参数（追踪、标识） ----
    /** 是否为非附魔效果，或已显示某些效果/消息？
     *  （否则打印标准"什么都没发生"） */
    bool obvious_effect = false;

    bool seen = false;              /**< 玩家是否看到了射线 */
    bool heard = false;             /**< 玩家是否听到了射线 */

    vector<coord_def> path_taken = {}; /**< 射线经过的路径 */

    // ---- 内部使用（通常不应在 beam.cc 外设置） ----
    int  extra_range_used = 0;      /**< 额外使用的射程 */
    bool aimed_at_feet = false;     /**< 瞄准了自己脚下 */
    bool msg_generated = false;     /**< 已输出适当消息 */
    bool noise_generated = false;   /**< 当前位置已生成噪音 */
    bool passed_target = false;     /**< 射线已超越目标 */
    bool in_explosion_phase = false;/**< 爆炸阶段（相对于射线阶段） */
    bool enchant_chaining_done = false; /**< 是否已链接到附近实体 */
    mon_attitude_type attitude = ATT_HOSTILE; /**< 发射者的态度 */
    int foe_ratio = 0;           /**< 100倍敌人比例（见 mons_should_fire()） */
    map<mid_t, int> hit_count;   /**< 目标被影响的次数统计 */
    int foes_hurt = 0;               /**< 实际受伤的敌人数量 */
    int foes_helped = 0;             /**< 实际受益的敌人数量 */
    int friends_hurt = 0;            /**< 实际受伤的友军数量 */
    int friends_helped = 0;          /**< 实际受益的友军数量 */

    /** 对到达的每个角色执行的远程攻击（用于远程攻击射线） */
    ranged_attack* ranged_atk = nullptr;

    beam_tracer* tracer = nullptr;   /**< 追踪器 */

    bool chose_ray = false;          /**< 是否选择了特定的射线方向 */
    bool overshoot_prompt = true;    /**< 当盟友在目标后方时发出警告 */
    bool friendly_past_target = false; /**< 发射后发现目标后方有友军 */

    int       bounces = 0;           /**< 射线在墙壁上的弹跳次数 */
    coord_def bounce_pos = {0,0};    /**< 最近一次墙壁弹跳位置（反射时重置） */

    coord_def last_affected_actor_pos = {0,0}; /**< 受此射线影响的最后实体的位置 */

    int   reflections = 0;           /**< 射线在盾牌上的反射次数 */
    mid_t reflector = MID_NOBODY;    /**< 最近反射射线的实体 */

    bool use_target_as_pos = false;  /**< pos() 应返回 ::target() */

    ray_def     ray;                 /**< 在此特定射线上发射 */

    // 仅在使用 USE_TILE 时有效
    tileidx_t tile_beam = 0;         /**< 射线使用的瓦片 */
    tileidx_t tile_explode = 0;      /**< 爆炸使用的瓦片 */

private:
    bool can_see_invis = false;     /**< 能否看见隐形实体 */
    bool nightvision = false;       /**< 夜视能力 */

    bool can_trigger_bullseye = false; /**< 能否触发靶心效果 */

public:
    /** 是否为附魔法术（不可格挡/闪避，使用意志力） */
    bool is_enchantment() const;
    void set_target(const dist &targ);
    void set_agent(const actor *agent);
    void setup_retrace();
    void precalc_agent_properties();

    /** 根据射线源返回 YOU_KILL 或 MON_KILL */
    killer_type  killer() const;

    kill_category whose_kill() const;

    actor* agent(bool ignore_reflections = false) const;

    void fire();                            /**< 发射此射线 */
    void fire(beam_tracer& tracer);          /**< 使用追踪器发射 */
    void fire_as_ranged_attack(ranged_attack& atk); /**< 以远程攻击形式发射 */

    /** 返回简称（若设置了 short_name 则返回，否则返回合理的默认值） */
    string get_short_name() const;
    string get_source_name() const;

    bool visible() const;                   /**< 射线是否可见 */

    bool can_affect_actor(const actor *act) const; /**< 能否影响指定实体 */
    bool can_affect_wall(const coord_def& p, bool map_knowledge = false) const;
    bool harmless_to_player() const;       /**< 对玩家无害 */
    bool ignores_monster(const monster* mon) const;
    bool ignores_player() const;
    bool can_knockback(int dam = -1) const; /**< 能否造成击退 */
    bool can_pull(const actor &act, int dam = -1) const; /**< 能否拉拽实体 */
    bool god_cares() const;                /**< 神祇是否会对此射线不悦 */
    bool is_harmless(const monster* mon) const;
    bool nasty_to(const monster* mon) const;
    bool nice_to(const monster_info& mi) const;
    bool has_saving_throw() const;         /**< 是否有豁免检定 */

    void draw(const coord_def& p, bool force_refresh=true); /**< 绘制射线 */

    // ---- 爆炸相关 ----
    bool explode(bool show_more = true, bool hole_in_the_middle = false);
    bool explode(beam_tracer& tracer, bool show_more = true,
                 bool hole_in_the_middle = false);
    void refine_for_explosion(const string& explode_msg = "");
    bool explosion_draw_cell(const coord_def& p);
    void explosion_affect_cell(const coord_def& p);
    void determine_affected_cells(explosion_map& m, const coord_def& delta,
                                  int count, int r,
                                  bool stop_at_statues, bool stop_at_walls);
    void special_explode();

    bool self_targeted() const;             /**< 是否以自己为目标 */

    coord_def get_last_affected_pos(int step = 0); /**< 获取最后受影响的位置 */

    /** 设置假射线类型（用于未初始化的射线效果） */
private:
    void do_fire();                 /**< 执行发射逻辑 */
    void initialise_fire();         /**< 初始化发射 */

    // ---- 射线属性 ----
    coord_def pos() const;
    coord_def leg_source() const;
    cloud_type get_cloud_type() const;
    int get_cloud_pow() const;
    int get_cloud_size(bool min = false, bool max = false) const;
    bool is_blockable() const;           /**< 可否被格挡 */
    bool is_omnireflectable() const;     /**< 可否被全反射 */
    bool is_fiery() const;               /**< 是否为火焰射线 */
    bool can_burn_trees() const;         /**< 能否点燃树木 */
    bool is_bouncy(dungeon_feature_type feat) const; /**< 是否可在该地形上弹跳 */
    bool stop_at_target() const;
    bool is_reflectable(const actor &whom) const;
    bool found_player() const;
    bool need_regress() const;
    bool is_big_cloud() const;           /**< 是否在终点扩展为大云 */
    int range_used_on_hit() const;
    bool bush_immune(const monster &mons) const;

    int apply_to_hit_modifiers(int base_hit, const actor &target) const;

    void do_ranged_attack(actor& target); /**< 执行远程攻击 */

    set<string> message_cache;
    void emit_message(const char* msg);

    int apply_AC(const actor* victim, int hurted); /**< 应用护甲减免 */
    bool determine_damage(monster* mon, int& preac, int& postac, int& final); /**< 确定伤害 */

    /** 影响当前实体的各函数，均作用于 pos() 当前位置 */
    void step();
public:
    void affect_cell();              /**< 影响当前格子 */
    void affect_endpoint();          /**< 影响终点 */
    void affect_endpoint(beam_tracer& tracer);
private:
    void affect_wall();              /**< 影响墙壁 */
    void digging_wall_effect();      /**< 挖掘墙壁效果 */
    void sporangium_wall_effect();   /**< 孢子囊墙壁效果 */
    void burn_wall_effect();         /**< 燃烧墙壁效果 */
    void affect_ground();            /**< 影响地面 */
    void affect_place_clouds();      /**< 放置云雾 */
    void affect_place_explosion_clouds(); /**< 放置爆炸产生的云雾 */
    int range_used(bool leg_only = false) const; /**< 已使用的射程 */
    void finish_beam();              /**< 完成射线处理 */
    void drop_object();

    // These methods make the beam affect a specific actor, not
    // necessarily what's at pos().
public:
    void affect_actor(actor *act);
private:
    // ---- 怪物相关 ----
    void affect_monster(monster* m);
    void kill_monster(monster &m);
    bool check_for_friendly_past_target(monster* mon);
    bool attempt_block(monster* mon);
    void update_hurt_or_helped(monster* mon);
    void enchantment_affect_monster(monster* mon);
public:
    /** 尝试对怪物施加附魔（返回抵抗结果） */
    mon_resist_type try_enchant_monster(monster* mon, int &res_margin);
    /** 对怪物应用附魔效果 */
    mon_resist_type apply_enchantment_to_monster(monster* mon);
    /** 应用射线相关的神祇行为准则 */
    void apply_beam_conducts();
private:
    void apply_bolt_paralysis(monster* mons); /**< 应用射线麻痹 */
    void apply_bolt_petrify(monster* mons);   /**< 应用射线石化 */
    void handle_enchant_chaining(coord_def centre); /**< 处理附魔链接 */
    void monster_post_hit(monster* mon, int dmg); /**< 怪物被击中后的处理 */
    // ---- 玩家相关 ----
    void affect_player();
    bool misses_player();
public:
    void affect_player_enchantment(bool resistible = true);
private:
    void internal_ouch(int dam);              /**< 内部伤害处理 */
    // ---- 通用效果 ----
    void knockback_actor(actor *act, int dam); /**< 击退实体 */
    void pull_actor(actor *act, int dam);       /**< 拉拽实体 */

    // ---- 追踪器 ----
    void tracer_affect_player();
    void tracer_affect_monster(monster* mon);
    void tracer_enchantment_affect_monster(monster* mon);
    void tracer_nonenchantment_affect_monster(monster* mon);
    bool has_relevant_side_effect(monster* mon);

    // ---- 路径修改方法 ----
    void bounce();                  /**< 弹跳 */
    void reflect();                 /**< 反射 */
public:
    void choose_ray();              /**< 选择发射射线方向 */

    /** 是否为追踪模式 */
    bool is_tracer() const noexcept { return tracer != nullptr; }
    void set_is_tracer(bool value) noexcept;
};

/** 怪物根据属性调整射线伤害 */
int mons_adjust_flavoured(monster* mons, bolt &pbolt, int hurted,
                          bool doFlavouredEffects = true);

/** 用指定类型效果附魔实体。返回效果是否可见。 */
bool enchant_actor_with_flavour(actor* victim, const actor *atk,
                                beam_type flavour, int powc = 0);

/** 使怪物隐形 */
bool enchant_monster_invisible(monster* mon, const string &how);

/** 检查指定类型的附魔效果是否影响怪物 */
bool ench_flavour_affects_monster(actor *agent, beam_type flavour,
                                  const monster* mon, bool intrinsic_only = false);
/** 大规模附魔法术 */
spret mass_enchantment(enchant_type wh_enchant, int pow,
                            bool fail = false);
/** 附魔强度等级衰减 */
int ench_power_stepdown(int pow);

/** 毒化怪物 */
bool poison_monster(monster* mons, const actor* who, int levels = 1,
                    bool force = false, bool verbose = true);
/** 瘴气影响怪物 */
bool miasma_monster(monster* mons, const actor* who);
/** 对怪物施加粘性火焰 */
bool sticky_flame_monster(monster* mons, const actor* who, int dur,
                    bool verbose = true);
/** 对实体施加箭毒效果 */
bool curare_actor(actor* source, actor* target, string name,
                  string source_name, int bonus_poison = 0);
/** 银对受害者造成伤害 */
int silver_damages_victim(actor* victim, int damage, string &dmg_msg);
/** 发射怪物追踪器（用于 AI 判断是否应该发射） */
void fire_tracer(const monster* mons, targeting_tracer& tracer,
                 bolt &pbolt, bool explode_only = false,
                 bool explosion_hole = false);
/** 执行射线施法（zap） */
spret zapping(zap_type ztype, int power, bolt &pbolt,
                   bool needs_tracer = false, const char* msg = nullptr,
                   bool fail = false);
/** 发射部分玩家追踪器 */
void fire_partial_player_tracer(zap_type ztype, int power,
                                player_beam_tracer& tracer,
                                bolt &pbolt, int range = 0);
/** 玩家射线追踪（用于确认安全） */
bool player_tracer(zap_type ztype, int power, bolt &pbolt, int range = 0);

/** 创建地形水花效果 */
set<coord_def> create_feat_splash(coord_def center, int radius, int num, int dur,
                                  dungeon_feature_type new_feat = DNGN_SHALLOW_WATER);

/** 初始化射线索引 */
void init_zap_index();
/** 退出时清理射线信息 */
void clear_zap_info_on_exit();

/** 射线是否会爆炸 */
bool zap_explodes(zap_type ztype);
/** 射线是否为附魔法术 */
bool zap_is_enchantment(zap_type ztype);
/** 获取射线附魔强度 */
int zap_ench_power(zap_type z_type, int pow, bool is_monster);
/** 获取射线命中率 */
int zap_to_hit(zap_type z_type, int power, bool is_monster);
/** 获取射线伤害骰子 */
dice_def zap_damage(zap_type z_type, int power, bool is_monster, bool random = true);
/** 获取射线颜色 */
colour_t zap_colour(zap_type z_type);

/** 燃烧龙息伤害计算 */
dice_def combustion_breath_damage(int pow, bool allow_random = true);

/** 填充射线参数（根据射线类型设置 bolt 属性） */
void zappy(zap_type z_type, int power, bool is_monster, bolt &pbolt);
/** 父射线初始化子射线（用于分裂或连锁效果） */
void bolt_parent_init(const bolt &parent, bolt &child);

/** 爆炸噪音等级 */
int explosion_noise(int rad);

/** 全反射概率的分母（基于盾牌格挡值） */
int omnireflect_chance_denom(int SH);

/** 填充链接目标的坐标列表 */
void fill_chain_targets(const bolt& beam, coord_def centre,
                        vector<coord_def> &targs, bool random);

/** 为怪物设置瞄准射线 */
bolt setup_targeting_beam(const monster &mons);

/** 取消射线的玩家确认提示 */
bool cancel_beam_prompt(const bolt& beam, const player_beam_tracer& tracer);

/** 应用意志力绕过 */
int apply_willpower_bypass(const actor& source, int willpower);
int apply_willpower_bypass(const monster_info& source, int willpower);
/** 狡诈意志力减免 */
int guile_will_reduction(bool max = false);
