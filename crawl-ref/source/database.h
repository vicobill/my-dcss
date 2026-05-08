/**
 * @file
 * @brief 数据库查询系统。
 * @details 定义用于查询游戏文本数据库的接口函数，
 *          支持获取引用语录、详细描述、怪物语音、随机名称、
 *          帮助文本、FAQ 问答等内容。
 *          数据库后端支持 ndbm、db 和 SQLite 三种实现。
**/

#pragma once

#include <list>
#include <vector>

using std::vector;

#ifdef DB_NDBM
extern "C" {
#   include <ndbm.h>
}
#elif defined(DB_DBH)
extern "C" {
#   define DB_DBM_HSEARCH 1
#   include <db.h>
}
#elif defined(USE_SQLITE_DBM)
#   include "sqldbm.h"
#else
#   error DBM interfaces unavailable!
#endif

#define DPTR_COERCE char * /**< 数据库指针类型转换宏 */

/** 初始化数据库系统 */
void databaseSystemInit();
/** 关闭数据库系统 */
void databaseSystemShutdown();

/** 数据库查找过滤函数类型 */
typedef bool (*db_find_filter)(string key, string body);

/** 获取引用语录 */
string getQuoteString(const string &key);
/** 获取长描述文本 */
string getLongDescription(const string &key);

/** 通过正则表达式查找长描述键名 */
vector<string> getLongDescKeysByRegex(const string &regex,
                                      db_find_filter filter = nullptr);
/** 通过正则表达式查找长描述内容 */
vector<string> getLongDescBodiesByRegex(const string &regex,
                                        db_find_filter filter = nullptr);

/** 获取游戏开始描述 */
string getGameStartDescription(const string &key);

/** 获取怪物叫声字符串 */
string getShoutString(const string &monst, const string &suffix = "");
/** 获取怪物台词 */
string getSpeakString(const string &key);
/** 获取随机怪物名称 */
string getRandMonNameString(const string &montype);
/** 获取随机物品名称 */
string getRandNameString(const string &itemtype, const string &suffix = "");
/** 获取帮助文本 */
string getHelpString(const string &topic);
/** 获取杂项文本 */
string getMiscString(const string &misc, const string &suffix = "");
/** 获取提示文本 */
string getHintString(const string &key);
/** 获取附魔名称 */
string getEgoString(const string &key);

/** 获取所有 FAQ 的键 */
vector<string> getAllFAQKeys();
/** 获取 FAQ 问题 */
string getFAQ_Question(const string &key);
/** 获取 FAQ 答案 */
string getFAQ_Answer(const string &question);
