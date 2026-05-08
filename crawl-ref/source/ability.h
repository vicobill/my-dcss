/**
 * @file
 * @brief 与特殊能力相关的函数。
 * @details 定义游戏中的各种特殊能力（种族能力、神赐能力等）的数据结构、
 *          标志位和操作函数，包括能力列表查询、费用计算、激活检查等。
**/

#pragma once

#include <string>
#include <vector>

#include "ability-type.h"
#include "enum.h"
#include "player.h"

/** 天赋/能力条目结构 */
struct talent
{
    ability_type which;       /**< 能力类型 */
    int hotkey;               /**< 快捷键绑定 */
    int fail;                 /**< 失败率 */
    bool is_invocation;       /**< 是否为祈祷类能力 */
};

/** 能力标志位枚举 */
enum class abflag
{
    none                = 0x00000000,                   /**< 无标志 */
    breath              = 0x00000001,                   /**< 能力使用呼吸武器持续时长 */
    delay               = 0x00000002,                   /**< 能力有自身独立的延迟 */
    torment             = 0x00000004,                   /**< 折磨玩家 */
    quiet_fail          = 0x00000008,                   /**< 失败时无消息 */
    exhaustion          = 0x00000010,                   /**< 如果玩家已力竭则失败 */
    instant             = 0x00000020,                   /**< 使用不消耗时间 */
    conf_ok             = 0x00000040,                   /**< 即使在混乱状态下也能使用 */
    variable_mp         = 0x00000080,                   /**< 消耗可变数量的MP */
    curse               = 0x00000100,                   /**< 摧毁一个被诅咒的物品 */
    max_hp_drain        = 0x00000200,                   /**< 吸取最大生命值 */
    gold                = 0x00000400,                   /**< 消耗金币 */
    sacrifice           = 0x00000800,                   /**< 献祭（Ru神） */
    injury              = 0x00001000,                   /**< 消耗大量玩家HP */
    berserk_ok          = 0x00002000,                   /**< 即使在狂暴状态下也能使用 */
    card                = 0x00004000,                   /**< 抽牌（Nemelex神） */
    torchlight          = 0x00008000,                   /**< 消耗火炬之光（Yred神） */
    drac_charges        = 0x00010000,                   /**< 消耗龙息次数 */

    // targeting flags
    dir_or_target       = 0x10000000,                   /**< 使用 DIR_NONE 瞄准（方向或目标） */
    target              = 0x20000000,                   /**< 使用 DIR_TARGET 瞄准 */
    targeting_mask      = abflag::dir_or_target | abflag::target, /**< 瞄准模式掩码 */
    not_self            = 0x40000000,                   /**< 不能以自己为目标 */
};
DEF_BITFIELD(ability_flags, abflag);

class dist;

vector<ability_type> get_defined_abilities();
skill_type invo_skill(god_type god = you.religion);
int get_gold_cost(ability_type ability);
string nemelex_card_text(ability_type ability);
/** 将 Makhleb 神能力转换为对应的变异类型 */
mutation_type makhleb_ability_to_mutation(ability_type abil);
const string make_cost_description(ability_type ability);
/** 获取能力的魔力值消耗 */
unsigned int ability_mp_cost(ability_type abil);
int ability_range(ability_type abil);
ability_flags get_ability_flags(ability_type ability);
talent get_talent(ability_type ability);
string ability_name(ability_type ability, bool dbname = false);
vector<string> get_ability_names();
string get_ability_desc(const ability_type ability, bool need_title = true);
int choose_ability_menu(const vector<talent>& talents);
string describe_talent(const talent& tal);
skill_type abil_skill(ability_type abil);
int abil_skill_weight(ability_type abil);

/** 显示无法使用能力的消息 */
void no_ability_msg();
/** 激活一个能力（通过互动菜单） */
bool activate_ability();
/** 检查能力是否能被使用（基于状态、位置等条件） */
bool check_ability_possible(const ability_type ability, bool quiet = false);
/** 该能力是否有目标选择器 */
bool ability_has_targeter(ability_type abil);
/** 查找并返回能力的目标选择器 */
unique_ptr<targeter> find_ability_targeter(ability_type ability);
/** 激活给定的天赋能力 */
bool activate_talent(const talent& tal, dist *target = nullptr);
/** 判断能力是否与宗教相关 */
bool is_religious_ability(ability_type abil);
/** 判断能力是否为抽牌类能力 */
bool is_card_ability(ability_type abil);
/** 玩家是否拥有该能力 */
bool player_has_ability(ability_type abil, bool include_unusable = false);
/** 获取玩家的所有可用天赋能力 */
vector<talent> your_talents(bool include_unusable = false,
                            bool ignore_piety = false);
/** 字符串是否匹配某个能力名称 */
bool string_matches_ability_name(const string& key);
/** 根据名称查找能力类型 */
ability_type ability_by_name(const string &name);
/** 打印所有能力的列表 */
string print_abilities();
/** 修正能力类型（处理特殊情况） */
ability_type fixup_ability(ability_type ability);

/** 查找一个空的能力快捷键槽位 */
int find_ability_slot(ability_type abil, char firstletter = 'f');
/** 自动分配能力快捷键 */
int auto_assign_ability_slot(int slot);
/** 获取神灵赐予的所有能力 */
vector<ability_type> get_god_abilities(bool ignore_silence = true,
                                       bool ignore_piety = true,
                                       bool ignore_penance = true);
/** 交换两个能力槽位的快捷键位置 */
void swap_ability_slots(int index1, int index2, bool silent = false);

/** 将龙息能力转换为对应的法术 */
spell_type draconian_breath_to_spell(ability_type abil);
/** 计算龙息能力的力量 */
int draconian_breath_power(int shapeshifting_skill = -1);
