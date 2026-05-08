/**
 * @file directn.h
 * @brief 目标选择与方向控制
 * @details 提供玩家进行目标选择时的界面和逻辑，包括目标可视化标注器、
 *          目标选择行为定制、方向选择器及相关参数结构体，
 *          以及地物和怪物描述相关功能。
 */

#pragma once

#include <vector>

#include "command-type.h"
#include "enum.h"
#include "mon-info.h"
#include "targ-mode-type.h"
#include "targeting-type.h"
#include "view.h"

using std::vector;

struct describe_info;

/**
 * @brief 范围视图标注器
 * @details 在视图上显示法术或技能的作用范围。
 */
class range_view_annotator
{
public:
    /** @param range 目标范围计算器 */
    range_view_annotator(targeter *range);
    virtual ~range_view_annotator();
};

/**
 * @brief 怪物视图标注器
 * @details 在视图上标注特定的一组怪物。
 */
class monster_view_annotator
{
public:
    /** @param monsters 要标注的怪物列表 */
    monster_view_annotator(vector<monster *> *monsters);
    virtual ~monster_view_annotator();
};

/**
 * @brief 方向提示行为类
 * @details 用于修改方向选择器的行为，如按键处理、提示信息和目标描述。
 */
class targeting_behaviour
{
public:
    /** @param just_looking 是否仅为观察模式 */
    targeting_behaviour(bool just_looking = false);
    virtual ~targeting_behaviour();

    /** @brief 处理按键输入 */
    virtual command_type get_command(int key);

    /** @brief 是否强制重绘 */
    virtual bool should_redraw() const { return false; }
    /** @brief 清除重绘标记 */
    virtual void clear_redraw()  { return; }

    /** @brief 更新顶部提示文本 */
    virtual void update_top_prompt(string*) {}

    /** @brief 是否为已锁定目标 */
    virtual bool targeted() { return true; }

    /** @brief 获取错误信息 */
    virtual string get_error() { return ""; }

    /** @brief 获取目标怪物描述信息 */
    virtual vector<string> get_monster_desc(const monster_info& mi);
private:
    string prompt; /**< 提示文本 */

public:
    bool just_looking;                              /**< 是否仅为观察模式 */
    desc_filter get_desc_func;                      /**< 描述添加函数 */
    maybe_bool needs_path;                          /**< 是否需要路径 */
};

/**
 * @brief 方向选择器参数结构体
 * @details 配置方向选择器行为的所有参数。
 */
struct direction_chooser_args
{
    targeter *hitfunc;          /**< 命中检测函数 */
    targeting_type restricts;   /**< 目标限制类型 */
    targ_mode_type mode;        /**< 瞄准模式（敌对/友方等） */
    int range;                  /**< 最大射程 */
    bool just_looking;          /**< 是否仅为观察模式 */
    bool needs_path;            /**< 是否需要路径 */
    bool prefer_farthest;       /**< 是否优先选择最远目标 */
    bool try_multizap;          /**< 是否尝试寻找多击穿角度 */
    bool unrestricted;          /**< （调试模式）无限制 */
    bool allow_shift_dir;       /**< 是否允许基本方向瞄准 */
    bool is_ranged_attack;      /**< 是否为远程攻击 */
    bool is_piercing;           /**< 远程攻击是否穿透目标 */
    confirm_prompt_type self;   /**< 对准自己时的确认 */
    const char *target_prefix;  /**< 目标描述前缀 */
    string top_prompt;          /**< 顶部提示文本 */
    targeting_behaviour *behaviour; /**< 自定义行为（可 nullptr） */
    bool show_floor_desc;       /**< 是否描述当前目标的地面 */
    bool show_boring_feats;     /**< 是否显示普通地物 */
    desc_filter get_desc_func;  /**< 描述添加函数 */
    coord_def default_place;    /**< 默认起始位置 */

    direction_chooser_args() :
        hitfunc(nullptr),
        restricts(DIR_NONE),
        mode(TARG_ANY),
        range(-1),
        just_looking(false),
        needs_path(true),
        prefer_farthest(false),
        try_multizap(false),
        unrestricted(false),
        allow_shift_dir(true),
        is_ranged_attack(false),
        is_piercing(false),
        self(confirm_prompt_type::prompt),
        target_prefix(nullptr),
        behaviour(nullptr),
        show_floor_desc(false),
        show_boring_feats(true),
        get_desc_func(nullptr),
        default_place(0, 0)
    { }

};

class direction_chooser;

/**
 * @brief 方向选择器渲染器
 * @details 负责在 tiles 模式下渲染目标选择界面。
 */
class direction_chooser_renderer : public view_renderer
{
public:
    /** @param directn 关联的方向选择器 */
    direction_chooser_renderer(direction_chooser &directn) : m_directn(directn) {}
    void render(crawl_view_buffer& vbuf);
private:
    direction_chooser &m_directn; /**< 关联的方向选择器 */
};

class UIDirectionChooserView;

/**
 * @brief 方向选择器类
 * @details 处理玩家选择目标方向/位置的完整交互流程，
 *          包括键盘和鼠标输入、目标切换、描述显示等。
 */
class direction_chooser
{
    friend class direction_chooser_renderer;
    friend class UIDirectionChooserView;
public:
    /**
     * @param moves 输出参数，存储最终选择的方向/距离
     * @param args 配置参数
     */
    direction_chooser(dist& moves, const direction_chooser_args& args);
    /** @brief 非交互式模式的目标选择 */
    bool noninteractive();
    /** @brief 交互式选择方向 */
    bool choose_direction();
    /** @brief 获取当前目标的描述字符串 */
    string target_description() const;

private:
    /** @brief 更新目标有效性 */
    void update_validity();

    /** @brief 是否以物体为目标 */
    bool targets_objects() const;
    /** @brief 是否以敌人为目标 */
    bool targets_enemies() const;

    /** @brief 寻找默认目标位置 */
    coord_def find_default_target();
    /** @brief 寻找默认怪物目标 */
    coord_def find_default_monster_target();
    /** @brief 寻找默认物体目标 */
    coord_def find_default_object_target();

    /** @brief 处理命令 */
    bool process_command(command_type command);

    /** @brief 处理怪物列表循环命令 */
    void handle_mlist_cycle_command(command_type key_command);
    /** @brief 处理调试命令 */
    void handle_wizard_command(command_type key_command, bool* loop_done);
    /** @brief 处理移动按键 */
    void handle_movement_key(command_type key_command, bool* loop_done);

    /** @brief 检查点是否在范围内 */
    bool in_range(const coord_def& p) const;

    /** @brief 跳转到玩家位置 */
    void move_to_you();

    /**
     * @brief 循环到下一个/上一个有效目标
     * @param dir 方向（1 为下一个，-1 为上一个）
     */
    void cycle_target(int dir);

    /** @brief 循环到指定地物类型 */
    void cycle_feature(char feature_class);

    /** @brief 更新记忆中的上一目标 */
    void update_previous_target() const;

    /**
     * @brief 确认当前目标选择
     * @param allow_out_of_range 是否允许选择超出范围的目标
     * @param endpoint 是否选择端点
     * @return 是否成功
     */
    bool select(bool allow_out_of_range, bool endpoint);
    /** @brief 选择指南针方向 */
    bool select_compass_direction(const coord_def& delta);

    /** @brief 标记物品拾取，发起移动 */
    bool pickup_item();

    /** @brief 检查是否需要因信号中止选择 */
    bool handle_signals();

    /** @brief 重新初始化移动标记 */
    void reinitialize_move_flags();

    /** @brief 获取/设置当前目标 */
    const coord_def& target() const;
    void set_target(const coord_def& new_target);

    /** @brief 获取目标上的生物 */
    actor* targeted_actor() const;
    /** @brief 获取目标上的怪物 */
    monster* targeted_monster() const;

    /** @brief 计算视野内所有相关点和循环点 */
    void calculate_target_info();
    /** @brief 填充可触及物体的循环点（用于 Apportation） */
    void fill_object_cycle_points();
    /** @brief 填充指定地物类型的循环点 */
    void fill_feature_cycle_points(char feature_class);

    /**
     * @brief 寻找更可接受的目标默认位置
     * @param focus 关注的怪物
     * @return 更安全的瞄准位置
     */
    coord_def find_acceptable_aim(const monster* focus);

    // 向用户打印信息的函数，每个均附有示例输出。

    /** @brief 打印顶部提示（可被 targeting_behaviour 修改） */
    void print_top_prompt() const;

    /** @brief 打印按键提示帮助 */
    void print_key_hints() const;

    /**
     * @brief 打印目标描述
     * 示例：Here: An orc wizard, wielding a glowing orcish dagger...
     *       或：Apport: A short sword.
     */
    void print_target_description(bool &did_cloud) const;

    /** @brief 打印目标怪物描述 */
    void print_target_monster_description(bool &did_cloud) const;
    /** @brief 打印目标物体描述（用于法术如 Apportation） */
    void print_target_object_description() const;

    /** @brief 打印物品描述 */
    void print_items_description() const;

    /** @brief 打印地面描述 */
    void print_floor_description(bool boring_too) const;

    /** @brief 描述目标单元格的完整内容 */
    void describe_cell() const;

    /** @brief 更新目标到鼠标指针位置（tiles 模式） */
    bool tiles_update_target();

    /** @brief 显示首次打开的提示 */
    void show_initial_prompt();

    /** @brief 切换光束显示 */
    void toggle_beam();

    /** @brief 最终确定移动 */
    void finalize_moves();
    /** @brief 执行重绘 */
    void do_redraws();

    /** @brief 绘制瞄准光束 */
    void draw_beam(crawl_view_buffer &vbuf);
    /** @brief 高亮召唤者 */
    void highlight_summoner(crawl_view_buffer &vbuf);
    /** @brief 寻找召唤者位置 */
    coord_def find_summoner();

    /** @brief 当前目标是否是玩家自己 */
    bool looking_at_you() const;

    /** @brief 当前移动是否有效 */
    bool move_is_ok() const;

    /** @brief 完整描述目标 */
    void full_describe();
    /** @brief 描述目标 */
    void describe_target();
    /** @brief 显示帮助 */
    void show_help();

    // ==== 参数 ====
    dist& moves;                /**< 输出：最终选择 */
    targeting_type restricts;   /**< 目标类型限制 */
    targ_mode_type mode;        /**< 敌对/友方模式 */
    int range;                  /**< 最大射程 */
    bool just_looking;          /**< 是否仅为观察 */
    bool prefer_farthest;       /**< 优先选择最远目标 */
    bool try_multizap;          /**< 是否尝试多击穿角度 */
    bool allow_shift_dir;       /**< 允许基本方向瞄准 */
    confirm_prompt_type self;   /**< 瞄准自己的确认提示 */
    const char *target_prefix;  /**< 目标描述前缀 */
    string top_prompt;          /**< 顶部提示文本 */
    targeting_behaviour *behaviour; /**< 自定义行为 */
    bool show_floor_desc;       /**< 是否显示地面描述 */
    bool show_boring_feats;     /**< 是否显示普通地物 */
    targeter *hitfunc;          /**< 命中检测函数 */
    bool is_ranged_attack;      /**< 是否为远程攻击 */
    bool is_piercing;           /**< 远程攻击是否穿透 */
    bool is_autotargeting;      /**< 是否在非交互式自动瞄准中 */
    coord_def default_place;    /**< 起始位置 */

    // ==== 内部数据 ====
    ray_def beam;               /**< 当前光束 */
    bool show_beam;             /**< 用户是否希望显示光束 */
    bool have_beam;             /**< 当前存储的光束是否有效 */

    int cycle_index;                /**< 循环位置当前索引 */
    vector<coord_def> cycle_pos;    /**< 通过 +/- 循环的坐标列表 */

    char feature_cache_type;                    /**< 缓存的特性位置类型 */
    vector<coord_def> feature_cycle_pos;        /**< 地物循环位置列表 */

    bool harmful_to_player;         /**< 避免瞄准影响玩家位置 */

    /** 所有可见且可能被影响的怪物目标 */
    vector<monster*> valid_targs;

    /** 某些法术（如 Magnavolt）优先选择的瞄准点 */
    vector<coord_def> preferred_targs;

    /** 所有视野内的友方单位 */
    vector<monster*> valid_friends;

    /** 需要重绘的内容 */
    bool need_viewport_redraw;  /**< 需要重绘视口 */
    bool need_cursor_redraw;    /**< 需要重绘光标 */
    bool need_text_redraw;      /**< 需要重绘文本 */
    bool need_all_redraw;       /**< 以上全部 */

    /** 玩家是否自己移动了光标 */
    bool player_changed_target;

    /** 默认行为，跨实例保存 */
    static targeting_behaviour stock_behaviour;

    direction_chooser_renderer renderer; /**< 渲染器 */

    bool unrestricted;  /**< （调试模式）无限制 */
public:
    bool force_cancel;  /**< 强制取消 */
    bool needs_path;    /**< 是否在瞄准时计算射线路径 */
};

/**
 * @brief 怪物装备描述级别枚举
 */
enum mons_equip_desc_level_type
{
    DESC_WEAPON,                 /**< 仅描述武器 */
    DESC_NOTEWORTHY,             /**< 描述值得注意的装备 */
    DESC_NOTEWORTHY_AND_WEAPON, /**< 武器和值得注意的装备 */
    DESC_FULL,                   /**< 完整描述所有装备 */
};

/**
 * @brief 方向选择主函数
 * @param moves 输出参数
 * @param args 选择参数
 */
void direction(dist &moves, const direction_chooser_args& args);

/** @brief 获取单元格鼠标悬停标签 */
string get_cell_mouseover_tag(const coord_def &gc);
/** @brief 完整描述指定方块 */
bool full_describe_square(const coord_def &c, bool cleanup = true);

/** @brief 获取指定位置的完整描述 */
string get_square_desc(const coord_def &pos);
/** @brief 获取单元格中的怪物描述 */
string cell_monster_description(const coord_def& pos, bool include_areas = false,
                                targeting_behaviour* behavior = nullptr);
/** @brief 获取单元格中的物品描述 */
string cell_items_description(const coord_def& pos);
/** @brief 获取单元格的地面描述 */
string cell_floor_description(const coord_def& pos, bool boring_too);

/** @brief 获取怪物状态描述符列表 */
vector<string> get_monster_status_descriptors(const monster_info& mi);

/** @brief 描述站立的地面 */
void describe_floor();
/** @brief 走在装饰性地物上的回调 */
void _walk_on_decor(dungeon_feature_type new_grid);
/** @brief 获取怪物装备描述 */
string get_monster_equipment_desc(const monster_info& mi,
                                  mons_equip_desc_level_type level = DESC_FULL,
                                  description_level_type mondtype = DESC_A,
                                  bool print_attitude = false);

/** @brief 获取指定位置的地物描述 */
string feature_description_at(const coord_def& where, bool covering = false,
                              description_level_type dtype = DESC_A);
/** @brief 获取原始地物描述 */
string raw_feature_description(const coord_def& where);
/** @brief 获取地物类型描述 */
string feature_description(dungeon_feature_type grid,
                           const string & cover_desc = "",
                           description_level_type dtype = DESC_A,
                           level_id place = level_id::current());

/** @brief 通过描述模式查找匹配的地物类型 */
vector<dungeon_feature_type> features_by_desc(const base_pattern &pattern);

/** @brief 完整描述当前视图 */
void full_describe_view();
/** @brief 执行环视操作 */
void do_look_around(const coord_def &whence = coord_def(0, 0));
/** @brief 获取观察位置 */
bool get_look_position(coord_def *c);

#ifdef USE_TILE
/** @brief 目标选择鼠标点击处理 */
bool targeting_mouse_select(const coord_def &gc);
/** @brief 目标选择鼠标移动处理 */
bool targeting_mouse_move(const coord_def &gc);
#endif

/** @brief 9 方向罗盘常量 */
extern const struct coord_def Compass[9];
