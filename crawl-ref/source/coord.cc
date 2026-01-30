#include "AppHdr.h"

#include "coord.h"

#include "state.h"
#include "viewgeom.h"

//////////////////////////////////////////////////////////////////////////
// Vector2Int

int grid_distance(const Vector2Int& p1, const Vector2Int& p2)
{
    return (p2 - p1).rdist();
}

int distance2(const Vector2Int& p1, const Vector2Int& p2)
{
    return (p2 - p1).abs();
}

bool adjacent(const Vector2Int& p1, const Vector2Int& p2)
{
    return grid_distance(p1, p2) <= 1;
}

bool map_bounds_with_margin(Vector2Int p, int margin)
{
    return p.x >= X_BOUND_1 + margin && p.x <= X_BOUND_2 - margin
           && p.y >= Y_BOUND_1 + margin && p.y <= Y_BOUND_2 - margin;
}

Vector2Int clip(const Vector2Int &p)
{
    if (crawl_state.game_is_arena())
    {
        const Vector2Int &ul = crawl_view.glos1; // Upper left
        const Vector2Int &lr = crawl_view.glos2; // Lower right
        int x = p.x % (lr.x - ul.x + 1);
        int y = p.y % (lr.y - ul.y + 1);
        return Vector2Int(x, y);
    }
    int x = abs(p.x) % (GXM - 1) + MAPGEN_BORDER - 1;
    int y = abs(p.y) % (GYM - 1) + MAPGEN_BORDER - 1;
    return Vector2Int(x, y);
}

Vector2Int random_in_bounds()
{
    if (crawl_state.game_is_arena())
    {
        const Vector2Int &ul = crawl_view.glos1; // Upper left
        const Vector2Int &lr = crawl_view.glos2; // Lower right
        Vector2Int res;
        res.x = random_range(ul.x, lr.x - 1);
        res.y = random_range(ul.y, lr.y - 1);
        return res;
    }
    else
    {
        Vector2Int res;
        res.x = random_range(MAPGEN_BORDER, GXM - MAPGEN_BORDER - 1);
        res.y = random_range(MAPGEN_BORDER, GYM - MAPGEN_BORDER - 1);
        return res;
    }
}

// Coordinate system conversions.

Vector2Int player2grid(const Vector2Int &pc)
{
    return pc + you.pos();
}

Vector2Int grid2player(const Vector2Int &gc)
{
    return gc - you.pos();
}

//rotates a Vector2Int that points to an adjacent square
//clockwise (direction > 0), or counter-clockwise (direction < 0)
Vector2Int rotate_adjacent(Vector2Int vector, int direction)
{
    int xn, yn;

    xn = vector.x - sgn(direction) * vector.y;
    yn = sgn(direction) * vector.x + vector.y;
    vector.x = xn;
    vector.y = yn;
    return vector.sgn();
}

Vector2Int clamp_in_bounds(const Vector2Int &p)
{
    return Vector2Int(
        min(X_BOUND_2 - 1, max(X_BOUND_1 + 1, p.x)),
        min(Y_BOUND_2 - 1, max(Y_BOUND_1 + 1, p.y)));
}
