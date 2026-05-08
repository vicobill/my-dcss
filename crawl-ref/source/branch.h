/**
 * @file
 * @brief 地城分支系统。
 * @details 定义游戏中各地城分支（如地牢、兽人洞穴、蛇巢等）的数据结构
 *          Branch 及相关操作函数。包含分支间的连接关系、深度、标志、
 *          名称、符文等信息。
 */

#pragma once

#include <vector>

#include "enum.h"
#include "branch-type.h"
#include "item-prop-enum.h"
#include "player.h"

#define BRANCH_NOISE_AMOUNT 6

using std::vector;

typedef set<string> string_set;

/** 分支标志位 */
enum class brflag
{
    none                = 0,        /**< 无标志 */

    no_map              = (1 << 0), /**< 无法被魔法映射或记忆 */
    islanded            = (1 << 1), /**< 可能存在无楼梯的孤立区域 */
    no_x_level_travel   = (1 << 2), /**< 无法进行跨层旅行 */
    no_items            = (1 << 3), /**< 分支不会获得随机物品 */
    dangerous_end       = (1 << 4), /**< 底层比正常情况更危险 */
    spotty              = (1 << 5), /**< 以更开阔的路径连接密室，而非走廊 */
    no_shafts           = (1 << 6), /**< 不生成随机竖井 */
    fully_map           = (1 << 7), /**< 进入时完全映射楼层，无探索、陷阱、虔敬或治疗 */
};
DEF_BITFIELD(branch_flags_t, brflag);

/** 分支环境噪音等级 */
enum class branch_noise
{
    normal,     /**< 正常 */
    quiet,      /**< 安静 */
    loud,       /**< 嘈杂 */
};

static const int DEFAULT_MON_DIE_SIZE = 12; /**< 默认怪物生命骰大小 */
static const int HELL_MON_DIE_SIZE = 6;     /**< 地狱怪物生命骰大小 */

/** 地城分支数据结构 */
struct Branch
{
    branch_type id;              /**< 分支ID */
    branch_type parent_branch;   /**< 父分支 */

    int mindepth;                /**< 该分支在父分支中出现的最小/最大深度 */
    int maxdepth;

    int numlevels;               /**< 分支层数 */
    int absdepth;                /**< 基础物品生成/等深度 */

    branch_flags_t branch_flags; /**< 分支标志 */

    dungeon_feature_type entry_stairs;  /**< 入口楼梯类型 */
    dungeon_feature_type exit_stairs;   /**< 出口楼梯类型 */
    dungeon_feature_type escape_feature; /**< 逃生特征（用于不允许上行活板门的分支） */
    const char* shortname;      /**< 简称（如 "Slime Pits"） */
    const char* longname;       /**< 全称（如 "The Pits of Slime"） */
    const char* abbrevname;     /**< 缩写（如 "Slime"） */
    const char* entry_message;  /**< 进入消息 */
    colour_t floor_colour;      /**< 地板颜色（Zot需要特殊处理） */
    colour_t rock_colour;       /**< 岩石颜色 */
    int travel_shortcut;        /**< 旅行快捷按键 */
    vector<rune_type> runes;    /**< 包含的符文 */
    branch_noise ambient_noise; /**< 环境噪音（影响噪音响度） */
    int mon_die_size;           /**< 用于确定怪物/楼层等级的骰子大小 */

    vector<branch_type> descent_parents; /**< 下降父分支列表 */
    string_set uniq_map_tags;   /**< 该分支中使用的 buniq_* 地图标签 */
};

/** 分支遍历顺序类型 */
enum class branch_iterator_type
{
    logical,    /**< 逻辑顺序（按游戏流程） */
    danger,     /**< 按危险程度排序 */
};

/** 地城分支迭代器 */
class branch_iterator
{
public:
    branch_iterator(branch_iterator_type type = branch_iterator_type::logical);

    operator bool() const;
    const Branch* operator*() const;
    const Branch* operator->() const;
    branch_iterator& operator++();
    branch_iterator operator++(int);

private:
    const branch_type* branch_order() const;

private:
    branch_iterator_type iter_type;
    int i;
};

// ---- 全局分支数据 ----
extern const Branch branches[NUM_BRANCHES];           /**< 所有分支数组 */
extern FixedVector<level_id, NUM_BRANCHES> brentry;   /**< 分支入口层级 */
extern FixedVector<int, NUM_BRANCHES> brdepth;        /**< 分支深度 */
extern FixedVector<int, NUM_BRANCHES> branch_bribe;   /**< 分支贿赂进度 */
extern branch_type root_branch;                        /**< 根分支（地牢入口） */

/** 获取玩家当前所在分支 */
const Branch& your_branch();

/** 是否在分支最底层 */
bool at_branch_bottom();
/** 是否为地狱子分支 */
bool is_hell_subbranch(branch_type branch);
/** 是否为地狱分支 */
bool is_hell_branch(branch_type branch);
/** 是否为随机子分支 */
bool is_random_subbranch(branch_type branch);
/** 分支是否与主地城相连 */
bool is_connected_branch(const Branch *branch);
bool is_connected_branch(branch_type branch);
bool is_connected_branch(level_id place);
/** 分支是否包含符文 */
bool branch_has_rune(branch_type branch);
/** 获取当前层级的父层级 */
level_id current_level_parent();

/** 根据缩写名称查找分支 */
branch_type branch_by_abbrevname(const string &branch, branch_type err = NUM_BRANCHES);
/** 根据简称查找分支 */
branch_type branch_by_shortname(const string &branch);

/** 获取指定位置的环境噪音等级 */
int ambient_noise(branch_type branch = you.where_are_you);

/** 获取指定坐标所在的分支 */
branch_type get_branch_at(const coord_def& pos);
/** 分支是否未完成 */
bool branch_is_unfinished(branch_type branch);

/** 获取父分支 */
branch_type parent_branch(branch_type branch);
/** 获取下降父分支列表 */
vector<branch_type> descent_parents(branch_type branch);

/** 分支噪音描述 */
string branch_noise_desc(branch_type br);
/** 分支符文描述 */
string branch_rune_desc(branch_type br, bool remaining_only);
/** 符文所在的分支位置 */
branch_type rune_location(rune_type rune);

/** 随机选择被禁用的分支 */
vector<branch_type> random_choose_disabled_branches();

/** 宝库是否已锁定 */
bool vaults_is_locked();
/** 锁定宝库 */
void lock_vaults();
/** 解锁宝库 */
void unlock_vaults();
