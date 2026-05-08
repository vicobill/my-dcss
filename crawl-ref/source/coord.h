#pragma once
/**
 * @file coord.h
 * @brief 坐标边界检查与坐标系统转换函数声明
 * @details 声明了地图坐标的边界检查函数（包括玩家可移动/挖掘区域的独占边界
 *          和地图可显示区域的包含边界），以及玩家坐标与网格坐标之间的转换函数。
 */

#include <functional>
#include <vector>

using std::function;
using std::vector;

coord_def random_in_bounds();

static inline bool in_bounds_x(int x)
{
    return x > X_BOUND_1 && x < X_BOUND_2;
}

static inline bool in_bounds_y(int y)
{
    return y > Y_BOUND_1 && y < Y_BOUND_2;
}

/** 检查 x 坐标是否在玩家可移动/可挖掘的独占边界范围内（不含边界） */
static inline bool in_bounds(int x, int y)
{
    return x > X_BOUND_1 && x < X_BOUND_2 && y > Y_BOUND_1 && y < Y_BOUND_2;
}

/**
 * 检查 x, y 坐标是否在地图可显示区域内（含边界）。
 * 注意：地形特征应使用 in_bounds()，地图边缘会保留一圈岩石作为边界框架。
 */
static inline bool map_bounds(int x, int y)
{
    return x >= X_BOUND_1 && x <= X_BOUND_2 && y >= Y_BOUND_1 && y <= Y_BOUND_2;
}

static inline bool in_bounds(const coord_def &p)
{
    return in_bounds(p.x, p.y);
}

static inline bool map_bounds(const coord_def &p)
{
    return map_bounds(p.x, p.y);
}

// Convert an invalid coordinate to a map_bounds coordinate by truncation.
coord_def clip(const coord_def &p);

/** 检查坐标点是否在地图范围内，并排除地图边缘指定的边距格数 */
bool map_bounds_with_margin(coord_def p, int margin) PURE;

// Determines if the coordinate is within bounds of an LOS array.
static inline bool show_bounds(const coord_def &p)
{
    return p.x >= 0 && p.x < ENV_SHOW_DIAMETER
           && p.y >= 0 && p.y < ENV_SHOW_DIAMETER;
}

int grid_distance(const coord_def& p1, const coord_def& p2) PURE;
int distance2(const coord_def& p1, const coord_def& p2) PURE;
bool adjacent(const coord_def& p1, const coord_def& p2) PURE;

/**
 * 不同坐标系统之间的转换函数
 * XXX: 将所有转换函数集中到这里？
 */

/** 将玩家视角坐标转换为网格坐标 */
coord_def player2grid(const coord_def& pc) PURE;
/** 将网格坐标转换为玩家视角坐标 */
coord_def grid2player(const coord_def& pc) PURE;
/** 将相邻坐标向量按指定方向旋转 */
coord_def rotate_adjacent(coord_def vector, int direction) PURE;

coord_def clamp_in_bounds(const coord_def &p) PURE;

/**
 * 获取以 center 为中心、半径环绕的一组坐标点。
 * @param center 中心坐标
 * @param aim 目标坐标
 * @param num 目标数量
 * @param is_okay 可选的过滤函数，默认为全部接受
 */
vector<coord_def> get_ring_spots(const coord_def& center, const coord_def& aim, int num,
                                 function<bool(const coord_def& pos)> is_okay = [](const coord_def&){return true;});

#ifdef ASSERTS
#  define ASSERT_IN_BOUNDS(where)                                           \
     ASSERTM(in_bounds(where), "%s = (%d,%d)", #where, (where).x, (where).y)
#  define ASSERT_IN_BOUNDS_OR_ORIGIN(where)               \
     ASSERTM(in_bounds(where) || (where).origin(),        \
            "%s = (%d,%d)", #where, (where).x, (where).y)
#else
#  define ASSERT_IN_BOUNDS(where)           ((void) 0)
#  define ASSERT_IN_BOUNDS_OR_ORIGIN(where) ((void) 0)
#endif
