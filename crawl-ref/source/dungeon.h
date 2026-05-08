/**
 * @file dungeon.h
 * @brief 地下城楼层构建功能
 * @details 提供地下城楼层构建的核心工具，包括地图掩码常量、区域定义、
 *          保险库（vault）放置、怪物和物品放置、连锁性检查、地图生成等。
 *          这是游戏地图生成系统的主接口。
 */

#pragma once

#include <algorithm>
#include <set>
#include <stdexcept>
#include <vector>

#include "env.h"
#include "mapdef.h"
#include "tag-version.h"

COMPILE_CHECK(sizeof(feature_property_type) <= sizeof(terrain_property_t));

/** @brief 构建方法键名 */
#define BUILD_METHOD_KEY "build_method_key"
/** @brief 布局类型键名 */
#define LAYOUT_TYPE_KEY  "layout_type_key"

// 参见 dungeon.cc 中 _build_overflow_temples() 了解溢出神庙的详细信息。
#define TEMPLE_GODS_KEY      "temple_gods_key"
#define OVERFLOW_TEMPLES_KEY "overflow_temples_key"
#define TEMPLE_MAP_KEY       "temple_map_key"
#define TEMPLE_SIZE_KEY      "temple_size_key"

#if TAG_MAJOR_VERSION == 34
#define TOMB_STONE_STAIRS_KEY "tomb_stone_stairs_key"
#endif
#define HATCH_NAME_PROP "_hatch_name"
#define HATCH_DEST_NAME_PROP "_hatch_dest_name"

#define TRANSPORTER_NAME_PROP "_transporter_name"
#define TRANSPORTER_DEST_NAME_PROP "_transporter_dest_name"

#define DESCENT_STAIRS_KEY "descent_stairs_gone"

/** @brief 无效地图索引 */
const unsigned short INVALID_MAP_INDEX = 10000;

// 应为 GXM 和 GYM 中的较大值
#define MAP_SIDE ((GXM) > (GYM) ? (GXM) : (GYM))

/**
 * @brief 地图掩码常量
 * @details 标记地图格子的各种属性。修改时请同时更新
 *          keyed_mapspec::set_mask 中的 flag_list！
 */
enum map_mask_type
{
    MMT_NONE            = 0x0,     /**< 无标记 */
    MMT_VAULT           = 0x01,    /**< 保险库中的格子 */
    MMT_NO_ITEM         = 0x02,    /**< 不在此放置随机物品 */
    MMT_NO_MONS         = 0x04,    /**< 不在此放置随机怪物 */
    MMT_NO_POOL         = 0x08,    /**< 不在此应用水池修复 */
    // 0x10  // 未使用
    MMT_NO_WALL         = 0x20,    /**< 不在此应用墙壁修复 */
    MMT_OPAQUE          = 0x40,    /**< 保险库可能阻碍连通性 */
    MMT_NO_TRAP         = 0x80,    /**< 不生成陷阱 */
    MMT_MIMIC           = 0x100,   /**< 地物拟态标记 */
    MMT_NO_MIMIC        = 0x200,   /**< 不应变身为拟态的地物 */
#if TAG_MAJOR_VERSION == 34
    MMT_WAS_DOOR_MIMIC  = 0x400,   /**< 曾经是门拟态的位置 */
#endif
    MMT_TURNED_TO_FLOOR = 0x800,   /**< 该地物被挖掘、拆除等变为地板 */
    MMT_PASSABLE        = 0x1000   /**< 可通行（用于确定楼层连通性） */
};

class dgn_region;
typedef vector<dgn_region> dgn_region_list;

/**
 * @brief 地图构造否决异常
 * @details 当地图构造失败时抛出。
 */
struct dgn_veto_exception : public runtime_error
{
    dgn_veto_exception(const string& msg) : runtime_error(msg) {}
    dgn_veto_exception(const char *msg) : runtime_error(msg) {}
};

/**
 * @brief 地牢区域类
 * @details 定义地牢中的矩形区域，提供包含检测、重叠检测和随机点选取功能。
 */
class dgn_region
{
public:
    coord_def pos;  /**< 左上角坐标 */
    coord_def size; /**< 区域大小（宽×高） */

    /** @param left 左坐标 @param top 上坐标 @param width 宽度 @param height 高度 */
    dgn_region(int left, int top, int width, int height)
        : pos(left, top), size(width, height)
    {
    }

    /** @param _pos 左上角坐标 @param _size 大小 */
    dgn_region(const coord_def &_pos, const coord_def &_size)
        : pos(_pos), size(_size)
    {
    }

    /** @brief 默认构造（无效区域） */
    dgn_region() : pos(-1, -1), size()
    {
    }

    /** @brief 获取右下角坐标 */
    coord_def end() const
    {
        return pos + size - coord_def(1, 1);
    }

    /** @brief 获取随机边缘点 */
    coord_def random_edge_point() const;
    /** @brief 获取区域内随机点 */
    coord_def random_point() const;

    /**
     * @brief 通过左上和右下坐标创建区域
     * @param left 左
     * @param top 上
     * @param right 右
     * @param bottom 下
     */
    static dgn_region absolute(int left, int top, int right, int bottom)
    {
        return dgn_region(left, top, right - left + 1, bottom - top + 1);
    }

    /** @brief 通过坐标对创建绝对区域 */
    static dgn_region absolute(const coord_def &c1, const coord_def &c2)
    {
        return dgn_region(c1.x, c1.y, c2.x, c2.y);
    }

    /** @brief 检查值是否在区间内（含边界） */
    static bool between(int val, int low, int high)
    {
        return val >= low && val <= high;
    }

    /** @brief 检查点是否在区域内（含边界） */
    bool contains(const coord_def &p) const
    {
        return contains(p.x, p.y);
    }

    /** @brief 检查坐标是否在区域内 */
    bool contains(int xp, int yp) const
    {
        return xp >= pos.x && xp < pos.x + size.x
               && yp >= pos.y && yp < pos.y + size.y;
    }

    /** @brief 检查点是否在区域内部（不含边界） */
    bool fully_contains(const coord_def &p) const
    {
        return p.x > pos.x && p.x < pos.x + size.x - 1
               && p.y > pos.y && p.y < pos.y + size.y - 1;
    }

    /** @brief 检查是否与其他区域重叠 */
    bool overlaps(const dgn_region &other) const;
    /** @brief 检查是否与列表中任一区域重叠 */
    bool overlaps_any(const dgn_region_list &others) const;
    /** @brief 检查是否与列表中的区域重叠（考虑地图掩码） */
    bool overlaps(const dgn_region_list &others,
                  const map_mask &dgn_map_mask) const;
    /** @brief 检查是否与地图掩码区域重叠 */
    bool overlaps(const map_mask &dgn_map_mask) const;
};

/**
 * @brief 保险库放置结构体
 * @details 描述一个保险库（预定义地图片段）在地牢中的放置信息。
 */
struct vault_placement
{
public:
    coord_def pos;              /**< 放置位置（左上角） */
    coord_def size;             /**< 保险库大小 */

    map_section_type orient;    /**< 朝向 */
    map_def map;                /**< 地图定义 */
    vector<coord_def> exits;    /**< 出口坐标列表 */

    /** 玩家是否看到过此保险库的至少一个格子 */
    bool seen;

public:
    vault_placement();
    /** @brief 重置放置状态 */
    void reset();
    /** @brief 将地图应用到网格上 */
    void apply_grid();
    /** @brief 在指定坐标绘制地图 */
    void draw_at(const coord_def &c);
    /**
     * @brief 连接保险库出口
     * @param spotty 是否零散连接
     * @return 连接数量
     */
    int connect(bool spotty = false) const;
    /** @brief 获取指定坐标处的地图名称 */
    string map_name_at(const coord_def &c) const;
    /** @brief 获取指定坐标处的地物类型 */
    dungeon_feature_type feature_at(const coord_def &c);
    /** @brief 检查坐标是否为出口 */
    bool is_exit(const coord_def &c) const;
    /** @brief 检查坐标是否为空格 */
    bool is_space(const coord_def &c) const;
};

/**
 * @brief 保险库位置迭代器
 * @details 遍历一个保险库覆盖的所有格子。
 */
class vault_place_iterator
{
public:
    /** @param vp 保险库放置信息 */
    vault_place_iterator(const vault_placement &vp);
    /** @brief 检查迭代器是否有效 */
    operator bool () const;
    /** @brief 解引用获取当前坐标 */
    coord_def operator * () const;
    /** @brief 获取保险库内的相对位置 */
    coord_def vault_pos() const;
    const coord_def *operator -> () const;
    vault_place_iterator &operator ++ ();
    vault_place_iterator operator ++ (int);
private:
    const vault_placement &vault_place; /**< 保险库放置信息 */
    coord_def pos;                      /**< 当前位置 */
    coord_def tl, br;                   /**< 边界坐标 */
};

/**
 * @brief 保险库放置掩码的自动回复 RAII 类
 */
class unwind_vault_placement_mask
{
public:
    /** @param mask 新的放置掩码 */
    unwind_vault_placement_mask(const map_bitmask *mask);
    ~unwind_vault_placement_mask();
private:
    const map_bitmask *oldmask; /**< 保存的旧掩码 */
};

/** @brief 临时保险库列表 */
extern vector<vault_placement> Temp_Vaults;

/** @brief 当前保险库放置掩码 */
extern const map_bitmask *Vault_Placement_Mask;
/** @brief 各分支的唯一地图标签 */
extern FixedVector<string_set, NUM_BRANCHES> branch_uniq_map_tags;

/** @brief 获取唯一地图标签集合 */
set<string> &get_uniq_map_tags();
/** @brief 获取唯一地图名称集合 */
set<string> &get_uniq_map_names();

/** @brief 初始化楼层连通性 */
void init_level_connectivity();
/** @brief 读取楼层连通性数据 */
void read_level_connectivity(reader &th);
/** @brief 写入楼层连通性数据 */
void write_level_connectivity(writer &th);

/**
 * @brief 地下城构建入口
 * @param enable_random_maps 是否启用随机地图
 * @return 是否成功
 */
bool builder(bool enable_random_maps = true);

/** @brief 获取当前构建 X 坐标 */
int dgn_builder_x();
/** @brief 获取当前构建 Y 坐标 */
int dgn_builder_y();

/** @brief 清除所有保险库放置 */
void dgn_clear_vault_placements();
/** @brief 擦除未使用的保险库放置 */
void dgn_erase_unused_vault_placements();
/** @brief 重置玩家相关数据 */
void dgn_reset_player_data();

/** @brief 角度转弧度 */
double dgn_degrees_to_radians(int degrees);
/** @brief 检查某坐标是否与指定地物相邻 */
bool dgn_has_adjacent_feat(coord_def c, dungeon_feature_type feat);
/** @brief 获取边距内的随机点 */
coord_def dgn_random_point_in_margin(int margin);
/** @brief 从指定点获取随机半径内的点 */
coord_def dgn_random_point_from(const coord_def &c, int radius, int margin = 1);
/** @brief 寻找指定地物的标记 */
coord_def dgn_find_feature_marker(dungeon_feature_type feat);

/** @brief 生成 3 组双向石楼梯 */
void dgn_place_stone_stairs(bool maybe_place_hatches = false);

/** @brief 设置格子的颜色 */
void dgn_set_grid_colour_at(const coord_def &c, int colour);

/**
 * @brief 放置地图
 * @param map 地图定义
 * @param check_collision 是否检查碰撞
 * @param make_no_exits 是否不生成出口
 * @param pos 放置位置
 * @return 放置信息指针
 */
const vault_placement *dgn_place_map(const map_def *map,
                                     bool check_collision,
                                     bool make_no_exits,
                                     const coord_def &pos = INVALID_COORD);

/** @brief 安全放置地图（带异常处理） */
const vault_placement *dgn_safe_place_map(const map_def *map,
                                          bool check_collision,
                                          bool make_no_exits,
                                          const coord_def &pos = INVALID_COORD);

/** @brief 记录地图否决异常 */
void dgn_record_veto(const dgn_veto_exception &e);

/** @brief 清除保险库内存 */
void level_clear_vault_memory();
/** @brief 运行地图尾声处理 */
void run_map_epilogues();

struct shop_spec;
/** @brief 在指定位置放置特定类型的商店 */
void place_spec_shop(const coord_def& where, shop_type force_type);
/** @brief 放置指定规格的商店 */
void place_spec_shop(const coord_def& where, shop_spec &spec, int shop_level = 0);
/** @brief 获取商店类型所需的最低楼层等级 */
int greed_for_shop_type(shop_type shop, int level_number);
/** @brief 获取商店中售卖的物品类别 */
object_class_type item_in_shop(shop_type shop_type);
/** @brief 检查地物被摧毁后是否应保留记录 */
bool seen_destroy_feat(dungeon_feature_type old_feat);
/** @brief 检查坐标是否被特定掩码标记 */
bool map_masked(const coord_def &c, unsigned mask);
/** @brief 寻找附近指定类型的楼梯 */
coord_def dgn_find_nearby_stair(dungeon_feature_type stair_to_find,
                                coord_def base_pos, bool find_closest,
                                string hatch_name = "");

class mons_spec;
/**
 * @brief 在地图上放置怪物
 * @param mspec 怪物规格
 * @param where 位置
 * @param force_pos 是否强制设置在指定位置
 * @param generate_awake 是否生成唤醒状态
 * @param patrolling 是否巡逻
 * @return 生成的怪物指针
 */
monster *dgn_place_monster(mons_spec &mspec, coord_def where,
                           bool force_pos = false, bool generate_awake = false,
                           bool patrolling = false);
/**
 * @brief 在地图上放置物品
 * @param spec 物品规格
 * @param where 位置
 * @param level 物品等级
 * @return 放置的物品数量
 */
int dgn_place_item(const item_spec &spec,
                   const coord_def &where,
                   int level = INVALID_ABSDEPTH);

class item_list;
/** @brief 在指定位置放置多个物品 */
void dgn_place_multiple_items(item_list &list,
                              const coord_def& where);

/** @brief 设置分支的尾声回调 */
void dgn_set_branch_epilogue(branch_type br, string callback_name);

/** @brief 重置当前楼层 */
void dgn_reset_level(bool enable_random_maps = true);

/** @brief 注册一个保险库放置 */
const vault_placement *dgn_register_place(const vault_placement &place,
                                          bool register_vault);

/**
 * @brief 统计不连通的区域数量
 * @param choose_stairless 是否选择无楼梯区域
 * @param fill 填充地物类型
 * @return 不连通区域数量
 */
int dgn_count_disconnected_zones(
    bool choose_stairless,
    dungeon_feature_type fill = DNGN_UNSEEN);

/** @brief 统计传送区域数量 */
int dgn_count_tele_zones(bool choose_stairless);

/** @brief 区域替换地物 */
void dgn_replace_area(const coord_def& p1, const coord_def& p2,
                      dungeon_feature_type replace,
                      dungeon_feature_type feature,
                      unsigned mmask = 0);
void dgn_replace_area(int sx, int sy, int ex, int ey,
                      dungeon_feature_type replace,
                      dungeon_feature_type feature,
                      unsigned mmask = 0);

/** @brief 获取指定坐标的保险库 */
vault_placement *dgn_vault_at(coord_def gp);
/** @brief 标记指定坐标的保险库已被见过 */
void dgn_seen_vault_at(coord_def gp);
/** @brief 查找当前布局保险库 */
vault_placement *dgn_find_layout();

/** @brief 转储所有保险库地图信息 */
string dump_vault_maps();

/** @brief 检查格子是否可通行（旅行用） */
bool dgn_square_travel_ok(const coord_def &c);

/**
 * @brief 点对点寻路（重置 travel_point_distance！）
 * @param from 起点
 * @param to 终点
 * @param mapmask 地图掩码
 * @return 路径坐标列表
 */
vector<coord_def> dgn_join_the_dots_pathfind(const coord_def &from,
                                             const coord_def &to,
                                             uint32_t mapmask);

/** @brief 连接两点之间的路径 */
bool join_the_dots(const coord_def &from, const coord_def &to,
                   unsigned mmask,
                   bool (*overwritable)(dungeon_feature_type) = nullptr);
/** @brief 统计指定区域内某地物的数量 */
int count_feature_in_box(int x0, int y0, int x1, int y1,
                         dungeon_feature_type feat);
/** @brief 检查某个位置的门是否被否决 */
bool door_vetoed(const coord_def pos);

/** @brief 修复放置错误的物品 */
void fixup_misplaced_items();

/** @brief 放置传送器 */
void dgn_place_transporter(const coord_def &pos, const coord_def &dest);
/** @brief 从地图标记创建传送器 */
bool dgn_make_transporters_from_markers();

/** @brief 获取起始的绝对深度 */
int starting_absdepth();
/** @brief 检查是否在下降父分支中 */
bool in_descent_parent(branch_type branch);

/** @brief 具体化物品等级（从规格等级到实际等级） */
int concretize_item_level(int spec_level, int dgn_level = INVALID_ABSDEPTH);
