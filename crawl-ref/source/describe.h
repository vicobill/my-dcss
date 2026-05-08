/**
 * @file describe.h
 * @brief 游戏对象描述信息输出功能
 * @details 提供各类游戏对象（物品、怪物、法术、技能、地物等）的文本描述信息。
 *          包括物品描述、怪物图鉴、法术说明、武器伤害评级等功能。
 */

#pragma once

#include <functional>
#include <sstream>
#include <string>

#include "attack.h"
#include "command-type.h"
#include "deck-type.h"
#include "enum.h"
#include "mon-util.h"
#include "tag-version.h"

struct monster_info;

// 如果添加新的描述类型，请同时更新 externs.h 中的 item_description
/**
 * @brief 物品描述类型枚举
 */
enum item_description_type
{
    IDESC_WANDS = 0,    /**< 法杖 */
    IDESC_POTIONS,      /**< 药水 */
    IDESC_SCROLLS,      /**< 卷轴（特殊字段） */
    IDESC_RINGS,        /**< 戒指 */
#if TAG_MAJOR_VERSION == 34
    IDESC_SCROLLS_II,   /**< 卷轴（旧版遗留） */
#endif
    IDESC_STAVES,       /**< 杖类 */
    NUM_IDESC           /**< 描述类型总数 */
};

/**
 * @brief 物品描述模式枚举
 */
enum item_description_mode
{
    IDM_DEFAULT,    /**< 默认模式 */
    IDM_PLAIN,      /**< 纯文本模式 */
    IDM_DUMP,       /**< 转储模式 */
    IDM_MONSTER,    /**< 怪物视角模式 */
    NUM_IDM_TYPES,  /**< 描述模式总数 */
};

/**
 * @brief 描述信息结构体
 * @details 包含描述信息的各个组成部分，用于组合成完整的文本描述。
 */
struct describe_info
{
    ostringstream body;     /**< 主体描述内容 */
    string title;           /**< 标题 */
    string prefix;          /**< 前缀文本 */
    string suffix;          /**< 后缀文本 */
    string footer;          /**< 页脚文本 */
    string quote;           /**< 引用/引言文本 */
};

/** @brief 检查物品是否为可转储的神器 */
bool is_dumpable_artefact(const item_def &item);

/**
 * @brief 获取物品描述文本
 * @param item 物品
 * @param mode 描述模式
 * @return 描述字符串
 */
string get_item_description(const item_def &item,
                            item_description_mode mode = IDM_DEFAULT);

/**
 * @brief 宽格描述地物（包含操作选项）
 * @param pos 坐标
 * @param do_actions 是否显示操作选项
 * @return 是否成功
 */
bool describe_feature_wide(const coord_def& pos, bool do_actions=false);
/** @brief 描述地物类型 */
void describe_feature_type(dungeon_feature_type feat);
/**
 * @brief 获取云描述文本
 * @param cloud 云类型
 * @param include_title 是否包含标题
 * @return 描述字符串
 */
string get_cloud_desc(cloud_type cloud, bool include_title = true);
/** @brief 获取地物描述信息 */
void get_feature_desc(const coord_def &gc, describe_info &inf, bool include_extra = true);

/**
 * @brief 弹出物品描述界面
 * @return 用户执行的命令
 */
command_type describe_item_popup(const item_def &item,
                                 function<void (string&)> fixup_desc = nullptr,
                                 bool do_actions = false);
/**
 * @brief 描述物品
 * @return 是否成功
 */
bool describe_item(item_def &item, function<void (string&)> fixup_desc = nullptr,
    bool do_actions = true);
/** @brief 描述物品稀有度等级 */
string describe_item_rarity(const item_def &item);
/** @brief 获取物品详细描述 */
void get_item_desc(const item_def &item, describe_info &inf);
/** @brief 刻写标注到物品 */
void inscribe_item(item_def &item);
/** @brief 标记物品为目标 */
void target_item(item_def &item);
/** @brief 描述随机神器的特殊属性 */
void desc_randart_props(const item_def &item, vector<string> &lines);
/**
 * @brief 获取伤害评级
 * @param item 物品指针
 * @param rating_value 可选，输出评级数值
 * @return 评级描述字符串
 */
string damage_rating(const item_def *item, int *rating_value = nullptr);

/**
 * @brief 描述怪物
 * @param mi 怪物信息
 * @param footer 页脚文本
 * @return 描述行数
 */
int describe_monster(const monster_info &mi, const string& footer = "");

/** @brief 获取怪物图鉴描述 */
void get_monster_db_desc(const monster_info &mi, describe_info &inf,
                         bool &has_stat_desc, bool mark_spells=false);
/** @brief 获取地狱蛇的分支信息 */
branch_type serpent_of_hell_branch(monster_type m);
/** @brief 获取地狱蛇的 flavour 描述 */
string serpent_of_hell_flavour(monster_type m);

/** @brief 获取玩家法术描述 */
string player_spell_desc(spell_type spell);
/** @brief 获取法术描述信息 */
void get_spell_desc(const spell_type spell, describe_info &inf);
/**
 * @brief 描述法术
 * @param spelled 法术类型
 * @param mon_owner 可选的怪物所有者
 * @param item 可选的物品来源
 */
void describe_spell(spell_type spelled,
                    const monster_info *mon_owner = nullptr,
                    const item_def* item = nullptr);

/** @brief 描述能力 */
void describe_ability(ability_type ability);
/** @brief 描述卡组 */
void describe_deck(deck_type deck);
/** @brief 描述变异 */
void describe_mutation(mutation_type mut);
/** @brief 描述诅咒 */
void describe_bane(bane_type bane);
/** @brief 获取诅咒的长描述 */
string bane_long_description(bane_type bane, bool ignore_player = false);

/**
 * @brief 简短描述幽灵怪物
 * @param mon 怪物指针
 * @param abbrev 是否使用缩写
 * @return 描述字符串
 */
string short_ghost_description(const monster *mon, bool abbrev = false);
/** @brief 获取幽灵怪物的完整描述 */
string get_ghost_description(const monster_info &mi, bool concise = false);

/**
 * @brief 获取技能描述字符串
 * @param skill 技能类型
 * @param need_title 是否需要标题
 * @return 描述字符串
 */
string get_skill_description(skill_type skill, bool need_title = false);

/** @brief 描述技能 */
void describe_skill(skill_type skill);

/**
 * @brief 计算法术/魔杖的 hex（即死）概率
 * @param spell 法术类型
 * @param mon_owner 可选的怪物所有者
 * @param is_wand 是否来自魔杖
 * @return 概率百分比
 */
int hex_chance(const spell_type spell, const monster_info* mon_owner,
               bool is_wand = false);
/**
 * @brief 描述命中率
 * @param mi 怪物信息
 * @param result 输出流
 * @param weapon 可选的武器
 * @param verbose 是否详细输出
 * @param source 攻击来源
 * @param distance 距离
 */
void describe_to_hit(const monster_info& mi, ostringstream &result,
                     const item_def* weapon = nullptr, bool verbose = false,
                     attack *source = nullptr, int distance = 0);

/**
 * @brief 描述命中几率
 */
void describe_hit_chance(int hit_chance, ostringstream &result,
                         const item_def *weapon,
                         bool verbose = false, int distance_from = 0);

/**
 * @brief 获取命令描述
 * @param cmd 命令类型
 * @param terse 是否简短
 * @return 描述字符串
 */
string get_command_description(const command_type cmd, bool terse);

/** @brief 显示描述文本界面 */
int show_description(const string &body, const tile_def *tile = nullptr);
/** @brief 显示描述信息界面 */
int show_description(const describe_info &inf, const tile_def *tile = nullptr);
/** @brief 处理描述信息为最终文本 */
string process_description(const describe_info &inf, bool include_title = true);

/** @brief 获取体型形容词 */
const char* get_size_adj(const size_type size, bool ignore_medium = false);

/** @brief 获取珠宝的基础能力描述字符串 */
const char* jewellery_base_ability_string(int subtype);
/** @brief 获取物品的神器铭文 */
string artefact_inscription(const item_def& item);
/** @brief 向物品添加铭文 */
void add_inscription(item_def &item, string inscrip);

/** @brief 获取云的额外信息 */
string extra_cloud_info(cloud_type cloud_type);

/**
 * @brief 描述抗性等级
 * @param level 抗性等级
 * @param max 最大值
 * @param immune 是否免疫
 * @param allow_spacing 是否允许间距
 * @return 描述字符串
 */
string desc_resist(int level, int max = 1,
                   bool immune = false, bool allow_spacing = true);

/** @brief 获取玩家物种名称 */
string player_species_name();

/* 仅用于测试目的：请勿在其他地方使用 */
string _monster_habitat_description(const monster_info& mi);
