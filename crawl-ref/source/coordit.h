#pragma once

#include "actor.h"
#include "coord-circle.h"
#include "los-type.h"

#include <cstdint>
#include <vector>

using std::vector;

class rectangle_iterator : public iterator<forward_iterator_tag, Vector2Int>
{
public:
    rectangle_iterator(const Vector2Int& corner1, const Vector2Int& corner2);
    rectangle_iterator(const Vector2Int& center, int halfside,
                       bool clip_to_map = false);
    explicit rectangle_iterator(int x_border_dist, int y_border_dist = -1);
    operator bool() const PURE;
    Vector2Int operator *() const PURE;
    const Vector2Int* operator->() const PURE;

    virtual void operator ++ ();
    void operator ++ (int);
private:
    Vector2Int current, topleft, bottomright;
};

/**
 * @class random_rectangle_iterator
 * Iterator over coordinates in a rectangular region in a
 * random order. This iterator does not favour any given
 * direction, but is slower than rectangle_iterator.
 *
 * When this iterator has returned all elements, it will just
 * return the top left corner forever.
 */
class random_rectangle_iterator : public iterator<forward_iterator_tag,
                                                  Vector2Int>
{
public:
    random_rectangle_iterator(const Vector2Int& corner1,
                              const Vector2Int& corner2);
    explicit random_rectangle_iterator(int x_border_dist,
                                       int y_border_dist = -1);
    operator bool() const PURE;
    Vector2Int operator *() const PURE;
    const Vector2Int* operator->() const PURE;

    void operator ++ ();
    void operator ++ (int);
private:
    Vector2Int top_left;
    vector<Vector2Int> remaining;
    int current;
};

/**
 * @class radius_iterator
 * Iterator over coordinates in a circular region.
 *
 * The region can be a circle of any r²; furthermore, the cells can
 * be restricted to lie within LOS from the center (of any type)
 * centered at the same point), and to exclude the center.
 */
class radius_iterator : public iterator<forward_iterator_tag, Vector2Int>
{
public:
    radius_iterator(const Vector2Int center, int radius, circle_type ctype,
                    bool exclude_center = false);
    radius_iterator(const Vector2Int center, int radius, circle_type ctype,
                    los_type los, bool exclude_center = false);
    radius_iterator(const Vector2Int center, los_type los,
                    bool exclude_center = false);

    operator bool() const PURE;
    Vector2Int operator *() const PURE;
    const Vector2Int *operator->() const PURE;

    void operator ++ ();
    void operator ++ (int);

private:
    enum costate { RI_DONE, RI_START, RI_SE, RI_NE, RI_SW, RI_NW };
    int x, y, cost_x, cost_y, credit, credit_x, credit_y, base_cost, inc_cost;
    bool is_square;

    costate state;
    Vector2Int center;
    los_type los;
    Vector2Int current;    // storage for operator->
};

/**
 * @class vision_iterator
 * Iterator over coordinates in view of a certain actor.
 *
 * Uses the actor's see_cell method, which includes checks for scrying-like
 * effects as well as respecting the los_type
 */
class vision_iterator : public radius_iterator
{
public:
    explicit vision_iterator(const Actor& _who) :
        radius_iterator(_who.pos(), LOS_NONE), who(_who) {};

    void operator ++ ();
    void operator ++ (int);
private:
    const Actor& who;
};

class adjacent_iterator : public iterator<forward_iterator_tag, Vector2Int>
{
public:
    adjacent_iterator(const Vector2Int pos, bool _exclude_center = true)
        : center(pos), i(_exclude_center ? 8 : 9) {++(*this);};

    operator bool() const PURE;
    Vector2Int operator *() const PURE;
    const Vector2Int *operator->() const PURE;

    void operator ++ ();
    void operator ++ (int);
private:
    Vector2Int center;
    Vector2Int val;
    int i;
};

class orth_adjacent_iterator : public radius_iterator
{
public:
    explicit orth_adjacent_iterator(const Vector2Int& pos,
                                    bool _exclude_center = true) :
    radius_iterator(pos, 1, C_POINTY, _exclude_center) {}
};

/* @class distance_iterator
 * Iterates over coordinates in integer ranges.
 *
 * Unlike other iterators, it tries hard to not favourite any
 * particular direction (unless fair = false, when it saves some CPU).
 */
class distance_iterator : public iterator<forward_iterator_tag, Vector2Int>
{
public:
    distance_iterator(const Vector2Int& _center,
                    bool _fair = true,
                    bool exclude_center = true,
                    int _max_radius = GDM);
    operator bool() const PURE;
    Vector2Int operator *() const PURE;
    const Vector2Int *operator->() const PURE;

    const distance_iterator &operator ++();
    void operator ++(int);
    int radius() const;
private:
    Vector2Int center, current;
    vector<Vector2Int> lists[3], *vcur, *vnear, *vfar;
    int r, max_radius;
    int threshold;
    uint32_t icur, iend;
    bool fair;
    bool advance();
    void push_neigh(Vector2Int from, int dx, int dy);
};

class fair_adjacent_iterator
{
public:
    fair_adjacent_iterator(Vector2Int _center);

    operator bool() const noexcept PURE;
    Vector2Int operator *() const noexcept PURE;
    //const Vector2Int *operator->() const PURE;

    void operator ++ ();
    void operator ++ (int);
private:
    Vector2Int center;
    std::uint_fast32_t remaining; // used as an array of 8 4-bit numbers
    std::uint_fast8_t remaining_count;
};

# ifdef DEBUG_TESTS
void coordit_tests();
# endif
