/**
 * @file
 * @brief Ray definition
**/

#pragma once

#include "coord-def.h"
#include "fixedarray.h"
#include "geom2d.h"

typedef SquareArray<bool,1> reflect_grid;

struct RayDef
{
    geom::ray r;
    bool on_corner;
    int cycle_idx;

    RayDef() : on_corner(false), cycle_idx(-1) {}
    RayDef(const geom::ray& _r)
        : r(_r), on_corner(false), cycle_idx(-1) {}

    Vector2Int pos() const;
    bool advance();
    void bounce(const reflect_grid &rg);
    void nudge_inside();
    void regress();

    bool _valid() const;
};
