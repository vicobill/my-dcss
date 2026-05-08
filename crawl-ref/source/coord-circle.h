/**
 * @file coord-circle.h
 * @brief 圆形和矩形坐标区域定义
 * @details 定义圆形（circle_def）和矩形（rect_def）区域的类，
 *          支持不同形状的圆形：精确圆、方圆、锯齿圆和方形。
 *          提供坐标包含性测试、边界框计算等功能。
**/

#pragma once

/** @brief 圆形形状类型 */
enum circle_type
{
    C_CIRCLE,      /**< 标准圆形（使用预先平方的半径判定） */
    C_POINTY,      /**< 尖锐圆形（方形半径 r*r） */
    C_ROUND,       /**< 圆润圆形（方形半径 r*r+1） */
    C_SQUARE,      /**< 方形（半径为 r 的菱形） */
};

class rectangle_iterator;
class rect_def
{
    coord_def min;
    coord_def max;

public:
    rect_def() {}
    rect_def(const coord_def &min_, const coord_def &max_)
        : min(min_), max(max_) {}

    bool contains(const coord_def& p) const PURE;
    rect_def intersect(const rect_def& other) const PURE;
    rectangle_iterator iter() const;
};

#define RECT_MAP_BOUNDS (rect_def(coord_def(X_BOUND_1, Y_BOUND_1), \
                                  coord_def(X_BOUND_2, Y_BOUND_2)))

/*
 * Circles of different shapes; see circle_type for these.
 *
 * radius/radius_sq don't have meaning when global_los_radius is set.
 */
class circle_def
{
    // Are we tracking global LOS radius?
    bool global_los_radius;

    // Check against map bounds for containment?
    bool check_bounds;

    coord_def origin;

    int radius;
    int radius_sq;
    rect_def bbox;
    bool is_square;

public:
    // Circle around (0,0) with radius that tracks global LOS radius.
    // No bounds checking.
    circle_def();
    // Circle around origin with shape of given circle.
    circle_def(const coord_def &origin_, const circle_def &bds);
    // Circle around (0,0) of specified shape and size.
    // No bounds checking.
    explicit circle_def(int param, circle_type ctype);
    // Circle around given origin of specified shape and size.
    circle_def(const coord_def &origin_, int param, circle_type ctype);

    bool contains(const coord_def &p) const PURE;
    const rect_def& get_bbox() const PURE;
    const coord_def& get_center() const PURE;

private:
    void init(int param, circle_type ctype);
    void init_bbox();
};
