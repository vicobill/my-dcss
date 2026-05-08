/**
 * @file
 * @brief 命令系统和帮助系统。
 * @details 定义游戏中的各种命令处理函数，包括护甲/珠宝列表展示、
 *          各种帮助菜单（层级地图、瞄准、旅行、技能等）、
 *          以及命令处理主函数 process_command。
**/

#pragma once

#include <string>
#include <vector>

#include "cio.h"
#include "command-type.h"
#include "enum.h"
#include "format.h"

/** 列出所有护甲 */
void list_armour();
/** 列出所有珠宝 */
void list_jewellery();

/** 显示多个特定帮助主题 */
void show_specific_helps(const vector<string> keys);
/** 显示特定帮助主题 */
void show_specific_help(const string& key);
/** 显示层级地图帮助 */
void show_levelmap_help();
/** 显示瞄准帮助 */
void show_targeting_help();
/** 显示跨层旅行分支帮助 */
void show_interlevel_travel_branch_help();
/** 显示跨层旅行深度帮助 */
void show_interlevel_travel_depth_help();
/** 显示跨层旅行祭坛帮助 */
void show_interlevel_travel_altar_help();
/** 显示注释帮助 */
void show_annotate_help();
/** 显示储藏搜索帮助 */
void show_stash_search_help();
/** 显示技能菜单帮助 */
void show_skill_menu_help();
/** 显示法术库帮助 */
void show_spell_library_help();

/** 显示帮助（指定分区和关键词高亮） */
void show_help(int section = CK_HOME, string highlight_string = "");

/** 显示按键帮助菜单 */
int show_keyhelp_menu(const vector<formatted_string> &lines);

// XXX: 实际定义在 main.cc；可能应移至 command.cc
/** 处理命令 */
void process_command(command_type cmd, command_type prev_cmd = CMD_NO_CMD);

/**
 * 这是一个"丑陋的"hack：在期望返回按键码的地方返回命令。
 * 例如 getch_ck 函数返回鼠标输入时使用。
 */
int encode_command_as_key(command_type cmd) noexcept;
