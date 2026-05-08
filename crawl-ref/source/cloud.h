/**
 * @file
 * @brief 云雾系统。
 * @details 定义游戏中的云雾结构体 cloud_struct 及相关操作函数。
 *          处理云雾的创建、移动、删除、伤害计算和状态查询。
 *          包含各种云雾类型（毒雾、火雾、瘴气等）的管理。
**/

#pragma once

/** 云雾结构体 */
struct cloud_struct
{
    coord_def     pos;           /**< 位置 */
    cloud_type    type;          /**< 云雾类型 */
    int           decay;         /**< 衰减计时 */
    uint8_t       spread_rate;   /**< 扩散速率 */
    kill_category whose;         /**< 所属阵营 */
    killer_type   killer;        /**< 击杀者类型 */
    mid_t         source;        /**< 来源实体 mid */
    int           excl_rad;     /**< 排除半径（-1 表示临时） */

    cloud_struct() : pos(), type(CLOUD_NONE), decay(0), spread_rate(0),
                     whose(KC_OTHER), killer(KILL_NONE), source(MID_NOBODY),
                     excl_rad(-1)
    {
    }
    cloud_struct(coord_def p, cloud_type c, int d, int spread, kill_category kc,
                 killer_type kt, mid_t src, int excl);

    bool defined() const { return type != CLOUD_NONE; } /**< 是否有定义（非空） */
    bool temporary() const { return excl_rad == -1; }   /**< 是否为临时云雾 */
    int exclusion_radius() const { return excl_rad; }   /**< 排除半径 */

    actor *agent() const;               /**< 获取来源实体 */
    void set_whose(kill_category _whose);
    void set_killer(killer_type _killer);

    string cloud_name(bool terse = false) const; /**< 获取云雾名称 */
    /** 宣布实体被云雾吞没 */
    void announce_actor_engulfed(const actor *engulfee,
                                 bool beneficial = false) const;

    static kill_category killer_to_whose(killer_type killer);
    static killer_type   whose_to_killer(kill_category whose);
};

/** 云雾瓦片变化类型 */
enum cloud_tile_variation
{
    CTVARY_NONE,      /**< 固定瓦片 */
    CTVARY_DUR,       /**< 基于剩余持续时间的瓦片 */
    CTVARY_RANDOM,    /**< 每次重绘随机选择瓦片 */
    CTVARY_MUTAGENIC, /**< 变异云雾的瓦片 */
    CTVARY_VORTEX,    /**< 极地漩涡的瓦片 */
};

/** 云雾瓦片信息 */
struct cloud_tile_info
{
    tileidx_t base;                  /**< 云雾类型的基础瓦片 */
    cloud_tile_variation variation;  /**< 瓦片变化方式 */
};

/** 毒雾生命骰上限 */
#define MEPH_HD_CAP 21

/** 爆炸微粒能量键 */
#define BLASTMOTE_POWER_KEY "blastspark_power"
/** 爆炸微粒免疫键 */
#define BLASTMOTE_IMMUNE_KEY "blastmote_immune"

/** 获取指定位置的云雾指针 */
cloud_struct* cloud_at(coord_def pos);

/** 获取指定位置的云雾类型 */
cloud_type cloud_type_at(const coord_def &pos);
/** 指定位置的云雾是否属于玩家 */
bool cloud_is_yours_at(const coord_def &pos);

/** 删除所有云雾 */
void delete_all_clouds();
/** 删除指定位置的云雾 */
void delete_cloud(coord_def p);
/** 移除指定所有者的漩涡云雾 */
void remove_vortex_clouds(mid_t whose);
/** 移动云雾到新位置 */
void move_cloud(coord_def src, coord_def newpos);
/** 交换两个位置的云雾 */
void swap_clouds(coord_def p1, coord_def p2);

/** 随机行走（用于云雾扩散） */
coord_def random_walk(coord_def start, int dist);

/** 判断新云雾是否比现有云雾更强 */
bool cloud_is_stronger(cloud_type ct, const cloud_struct& cloud);
/** 放置云雾 */
bool place_cloud(cloud_type cl_type, const coord_def& ctarget,
                 int cl_range, const actor *agent,
                 int spread_rate = -1, int excl_rad = -1,
                 bool do_conducts = true);

/** 管理所有云雾的更新 */
void manage_clouds();
/** 描述云雾伤害 */
string desc_cloud_damage(cloud_type cl_type, bool vs_player);
/** 对实体施加云雾效果 */
void actor_apply_cloud(actor *act);
/** 实体是否免疫云雾 */
bool actor_cloud_immune(const actor &act, const cloud_struct &cloud);
bool actor_cloud_immune(const actor &act, cloud_type type);
/** 怪物是否回避云雾 */
bool mons_avoids_cloud(const monster* mons, coord_def pos,
                       bool placement = false);

/** 获取云雾颜色 */
colour_t get_cloud_colour(const cloud_struct &cloud);
/** 获取云雾的发起者位置 */
coord_def get_cloud_originator(const coord_def& pos);

/** 云雾是否造成伤害 */
bool is_damaging_cloud(cloud_type type, bool temp = false, bool yours = false);
/** 云雾是否随时间持续造成伤害 */
bool cloud_damages_over_time(cloud_type type, bool temp = false, bool yours = false);
/** 云雾是否无害 */
bool is_harmless_cloud(cloud_type type);
/** 云雾是否遮挡视线 */
bool is_opaque_cloud(cloud_type ctype);
/** 获取云雾类型的名称 */
string cloud_type_name(cloud_type type, bool terse = true);
/** 随机烟雾类型 */
cloud_type random_smoke_type();
/** 通过名称查找云雾类型 */
cloud_type cloud_name_to_type(const string &name);
/** 获取云雾类型的瓦片信息 */
const cloud_tile_info& cloud_type_tile_info(cloud_type type);
/** 云雾类型是否已从游戏中移除 */
bool cloud_is_removed(cloud_type type);

/** 开始静风效果 */
void start_still_winds();
/** 结束静风效果 */
void end_still_winds();
/** 用云雾围绕实体 */
void surround_actor_with_cloud(const actor* a, cloud_type cloud);

/** 混沌效果影响实体 */
bool chaos_affects_actor(actor* victim, actor* source);

/** 获取漩涡阶段 */
bool get_vortex_phase(const coord_def& loc);
