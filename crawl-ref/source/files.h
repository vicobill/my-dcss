/**
 * @file files.h
 * @brief 存档与文件系统功能
 * @details 提供游戏存档/读档、楼层保存/加载、文件路径操作、
 *          目录遍历、文件锁定、幽灵数据（bones）处理等功能。
 */

#pragma once

#include <cstdio>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "maybe-bool.h"

struct player_save_info;

/**
 * @brief 加载模式枚举
 */
enum load_mode_type
{
    LOAD_START_GAME,            /**< 游戏刚开始的新游戏 */
    LOAD_RESTART_GAME,          /**< 加载已有存档 */
    LOAD_ENTER_LEVEL,           /**< 正常进入一个楼层 */
    LOAD_VISITOR,               /**< 访问者模式：查看所有楼层 */
};

/**
 * @brief 危险路径异常
 * @details 当提供了不安全的文件路径时抛出此异常。
 */
struct unsafe_path : public runtime_error
{
    explicit unsafe_path(const string &msg) : runtime_error(msg) {}
    explicit unsafe_path(const char *msg) : runtime_error(msg) {}
};

/**
 * @brief 从 printf 格式创建 unsafe_path 异常
 * @details 使用此宏时需 #include "stringutil.h"
 */
#define unsafe_path_f(...) unsafe_path(make_stringf(__VA_ARGS__))

/** @brief 检查文件是否存在 */
bool file_exists(const string &name);
/** @brief 检查目录是否存在 */
bool dir_exists(const string &dir);
/** @brief 检查是否为绝对路径 */
bool is_absolute_path(const string &path);
/**
 * @brief 断言路径是安全的（可读）
 * @throws unsafe_path 如果路径不安全
 */
void assert_read_safe_path(const string &path);
/** @brief 获取文件大小 */
off_t file_size(FILE *handle);

/** @brief 获取目录下所有文件名 */
vector<string> get_dir_files(const string &dir);
/** @brief 获取目录下排序后的文件名 */
vector<string> get_dir_files_sorted(const string &dir);
/** @brief 获取目录下指定扩展名的文件 */
vector<string> get_dir_files_ext(const string &dir, const string &ext);
/** @brief 递归获取目录下指定扩展名的文件 */
vector<string> get_dir_files_recursive(const string &dirname,
                                       const string &ext = "",
                                       int recursion_depth = -1,
                                       bool include_directories = false);

/** @brief 验证数据目录的有效性 */
maybe_bool validate_data_dir(const string &d);
/** @brief 验证基础目录 */
void validate_basedirs();
/** @brief 获取数据文件的路径 */
string datafile_path(string basename, bool croak_on_fail = true,
                     bool test_base_path = false,
                     bool (*thing_exists)(const string&) = file_exists);

/** @brief 获取文件的父目录 */
string get_parent_directory(const string &filename);
/** @brief 获取文件名（不含目录） */
string get_base_filename(const string &filename);
/** @brief 获取缓存文件名 */
string get_cache_name(const string &filename);
/** @brief 获取相对于参考文件的路径 */
string get_path_relative_to(const string &referencefile,
                            const string &relativepath);
/** @brief 连接两个路径（用分隔符） */
string catpath(const string &first, const string &second);
/** @brief 规范化文件分隔符 */
string canonicalise_file_separator(const string &path);

/** @brief 检查并创建目录 */
bool check_mkdir(const string &what, string *dir, bool silent = false);

/** @brief 查找所有游戏类型的已有存档 */
vector<player_save_info> find_all_saved_characters();

/** @brief 打印存档 JSON 信息（不返回） */
NORETURN void print_save_json(const char *name);

/** @brief 获取存档文件名 */
string get_save_filename(const string &name);
/** @brief 获取存档目录中的文件名 */
string get_savedir_filename(const string &name);
/** @brief 获取版本化的存档目录路径 */
string savedir_versioned_path(const string &subdirs = "");
/** @brief 获取偏好设置文件名 */
string get_prefs_filename();
/** @brief 更改文件扩展名 */
string change_file_extension(const string &file, const string &ext);

/** @brief 获取文件的修改时间 */
time_t file_modtime(const string &file);
time_t file_modtime(FILE *f);
/** @brief 获取标题画面文件列表 */
vector<string> get_title_files();

class level_id;

/** @brief 新楼层的追踪器初始化 */
void trackers_init_new_level();

/** @brief 更新传送门入口 */
void update_portal_entrances();
/** @brief 重置传送门入口 */
void reset_portal_entrances();
/** @brief 生成指定楼层 */
bool generate_level(const level_id &l);
/** @brief 预生成地下城至指定位置 */
bool pregen_dungeon(const level_id &stopping_point);
/**
 * @brief 加载指定楼层
 * @param stair_taken 进入使用的楼梯/地物类型
 * @param load_mode 加载模式
 * @param old_level 原楼层 ID
 * @return 是否成功
 */
bool load_level(dungeon_feature_type stair_taken, load_mode_type load_mode,
                const level_id& old_level);
/** @brief 删除指定楼层 */
void delete_level(const level_id &level);
/** @brief 保存指定楼层 */
void save_level(const level_id& lid);

/**
 * @brief 保存游戏（可选择退出）
 * @param leave_game 是否退出游戏
 * @param bye 退出消息
 */
void save_game(bool leave_game, const char *bye = nullptr);

/**
 * @brief 保存游戏状态但不退出
 * @details 用于切换楼层时的中间保存。
 */
void save_game_state();

/** @brief 写入存档版本信息 */
void write_save_version(writer &file, save_version version);
/** @brief 读取存档版本信息 */
save_version get_save_version(reader &file);

/** @brief 检查存档文件是否存在 */
bool save_exists(const string& filename);
/** @brief 从存档恢复游戏 */
bool restore_game(const string& filename);

/** @brief 检查指定楼层是否已存在 */
bool is_existing_level(const level_id &level);

/**
 * @brief 楼层游历类
 * @details 临时保存当前楼层状态并跳转到另一楼层，之后自动返回。
 */
class level_excursion
{
protected:
    level_id original;              /**< 原始楼层 */
    bool ever_changed_levels;       /**< 是否曾切换过楼层 */
    bool allow_unvisited;           /**< 是否允许进入未访问过的楼层 */

public:
    level_excursion();
    ~level_excursion();

    /** @brief 跳转到指定楼层 */
    void go_to(const level_id &level);
};

/** @brief 楼层游历是否允许 */
bool level_excursions_allowed();

/**
 * @brief 禁用游历的 RAII 类
 * @details 在构造时禁用楼层游历，析构时恢复。
 */
class no_excursions
{
    bool prev; /**< 之前的允许状态 */
public:
    no_excursions();
    ~no_excursions();
};

/** @brief 保存幽灵数据（bones） */
void save_ghosts(const vector<ghost_demon> &ghosts, bool force = false,
                                                    bool use_store = true);
/** @brief 加载幽灵数据 */
bool load_ghosts(int max_ghosts, bool creating_level);
/** @brief 从骨头数据定义幽灵怪物 */
bool define_ghost_from_bones(monster& mons);
/** @brief 加载骨头文件 */
vector<ghost_demon> load_bones_file(string ghost_filename, bool backup=false);
/** @brief 写入幽灵版本信息 */
void write_ghost_version(writer &outf);
/** @brief 读取幽灵头部版本信息 */
save_version read_ghost_header(reader &inf);

/** @brief 打开文件（加锁模式） */
FILE *lk_open(const char *mode, const string &file);
/** @brief 独占方式打开文件 */
FILE *lk_open_exclusive(const string &file);
/** @brief 关闭已加锁的文件 */
void lk_close(FILE *handle);

/** @brief 锁定文件句柄 */
bool lock_file_handle(FILE *handle, bool write);
/** @brief 解锁文件句柄 */
bool unlock_file_handle(FILE *handle);

/**
 * @brief 文件锁定 RAII 类
 * @details 在构造时打开并锁定文件，析构时解锁关闭。
 */
class file_lock
{
public:
    /** @param filename 文件名 @param mode 打开模式 @param die_on_fail 失败时是否终止 */
    file_lock(const string &filename, const char *mode, bool die_on_fail = true);
    ~file_lock();
private:
    FILE *handle;       /**< 文件句柄 */
    const char *mode;   /**< 打开模式 */
    string filename;    /**< 文件名 */
};

/** @brief 以替换方式打开文件（创建新文件） */
FILE *fopen_replace(const char *name);
