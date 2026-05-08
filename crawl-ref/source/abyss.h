/**
 * @file
 * @brief 深渊专用功能
 * @details 提供深渊（Abyss）相关的功能函数，包括深渊形态变化、放逐处理、
 *          深渊生成、传送、符文位置跟踪等。还包含卢古努（Lugonu）的腐化等级功能。
**/

#pragma once

// 在深渊中移动区域时，移动包含玩家视野的方格
// 再加上一些额外余量，防止玩家在深渊移动后后退一步时迷失方向。
const int ABYSS_AREA_SHIFT_RADIUS = LOS_RADIUS + 2;
const int ABYSSAL_RUNE_MIN_LEVEL = 3;
extern const coord_def ABYSS_CENTRE;

/// 玩家需要获得多少经验值才能生成下一个出口/楼梯？
#define ABYSS_STAIR_XP_KEY "abyss_stair_xp" // 实际不是 XP……比较复杂
/// 此次深渊探索中是否因获得的经验值而生成过 XP 出口？
#define ABYSS_SPAWNED_XP_EXIT_KEY "abyss_spawned_xp_exit"
const int EXIT_XP_COST = 10; // 详情参考 _reduce_abyss_xp_timer()
// 但大约相当于元素召唤者充能经验值的一半

#define ABYSSAL_RUNE_LOC_KEY "abyssal_rune_loc"

/// 玩家在 XL 27 级时在深渊:5 层停留的时间
#define ABYSS_LOITERING_TIME_KEY "abyss_loitering_timer"

/** @brief 深渊状态 */
struct abyss_state
{
    coord_def major_coord;  /**< 主要坐标 */
    uint32_t seed;          /**< 随机种子 */
    uint32_t depth;         /**< 深度 */
    double phase;           /**< 相位 */
    level_id level;         /**< 层级 ID */
    bool destroy_all_terrain; /**< 是否摧毁所有地形 */
};

extern abyss_state abyssal_state;

void abyss_morph();

void banished(const string &who = "");
void check_banished();
void push_features_to_abyss();

int abyss_default_depth(bool max_possible = false);

void clear_abyssal_rune_knowledge();
void generate_abyss();
void maybe_shift_abyss_around_player();
void abyss_maybe_spawn_xp_exit();
void abyss_teleport(bool wizard_tele = false);
void save_abyss_uniques();
bool is_level_incorruptible(bool quiet = false);
bool is_level_incorruptible_monster();
void lugonu_corrupt_level(int power);
void lugonu_corrupt_level_monster(const monster &who);
void splash_corruption(coord_def centre);
void set_abyss_state(coord_def coord, uint32_t depth);
void destroy_abyss();
