/**
 * @file dgn-overview.h
 * @brief 楼层概览功能
 * @details 提供玩家已探索楼层的信息概览，包括标注系统（排除区域、
 *          独特怪物标注、传送门追踪等）。玩家可以通过概览查看当前
 *          和已访问楼层的摘要信息。
 */

#pragma once

#include <vector>

#include "stash.h"

/** @brief 清除概览数据 */
void overview_clear();

/** @brief 记录已见的重要地物（如传送门） */
void seen_notable_thing(dungeon_feature_type which_thing, const coord_def& pos);
/** @brief 移动重要地物的记录位置 */
bool move_notable_thing(const coord_def& orig, const coord_def& dest);
/** @brief 检查是否已知某传送门分支 */
bool overview_knows_portal(branch_type portal);
/** @brief 获取已知的某类传送门数量 */
int  overview_knows_num_portals(dungeon_feature_type portal);
/** @brief 显示概览界面 */
void display_overview();
/** @brief 取消标记某个地物 */
void unnotice_feature(const level_pos &pos);
/** @brief 获取概览描述字符串 */
string overview_description_string(bool display);
/** @brief 记录进入某个分支 */
void enter_branch(branch_type branch, level_id from);
/** @brief 标记被腐蚀的楼层 */
void mark_corrupted_level(level_id li);
/** @brief 记录已见到的追踪地物 */
void seen_tracked_feature(dungeon_feature_type feat);
/** @brief 记录已探索过的追踪地物 */
void explored_tracked_feature(dungeon_feature_type feat);

///////////////////////////////////////////////////////////
/**
 * @brief 设置楼层排除区域标注
 * @param str 标注文字
 * @param li 目标楼层
 */
void set_level_exclusion_annotation(string str,
                                    level_id li = level_id::current());
/** @brief 清除楼层排除区域标注 */
void clear_level_exclusion_annotation(level_id li = level_id::current());
/** @brief 设置独特怪物标注 */
void set_unique_annotation(monster* mons,
                           const level_id level = level_id::current());
/** @brief 移除独特怪物标注 */
void remove_unique_annotation(monster* mons);

/**
 * @brief 获取楼层标注字符串
 * @param li 目标楼层
 * @param skip_excl 是否跳过排除区域标注
 * @param skip_uniq 是否跳过独特怪物标注
 * @param use_colour 是否使用颜色
 * @param colour 使用的颜色值
 * @return 标注字符串
 */
string get_level_annotation(level_id li = level_id::current(),
                            bool skip_excl = false, bool skip_uniq = false,
                            bool use_colour = false, int colour = LIGHTRED);

/**
 * @brief 检查楼层标注是否包含指定字符串
 */
bool level_annotation_has(string str, level_id li = level_id::current());

/** @brief 为楼层添加标注（交互式） */
void annotate_level(level_id li);
/** @brief 执行标注操作 */
void do_annotate();
/** @brief 清除楼层的所有标注 */
void clear_level_annotations(level_id li);

class writer;
class reader;
/** @brief 序列化独特怪物标注 */
void marshallUniqueAnnotations(writer& outf);
/** @brief 反序列化独特怪物标注 */
void unmarshallUniqueAnnotations(reader& inf);
/** @brief 检查某分支是否可能存在连通性 */
bool connected_branch_can_exist(branch_type br);
