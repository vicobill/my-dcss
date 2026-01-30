using UnityEngine;

namespace Hmls.Gameplay
{
    public static class Coord
    {
        public const int GXM = 80;
        public const int GYM = 70;
        public const int BOUNDARY_BORDER = 1;
        public const int X_BOUND_1 = -1 + BOUNDARY_BORDER;
        public const int X_BOUND_2 = GXM - BOUNDARY_BORDER;
        public const int MAPGEN_BORDER = 2;
        public const int X_WIDTH = (X_BOUND_2 - X_BOUND_1 + 1);
        public const int Y_BOUND_1 = (-1 + BOUNDARY_BORDER);
        public const int Y_BOUND_2 = (GYM - BOUNDARY_BORDER);
        public const int Y_WIDTH = (Y_BOUND_2 - Y_BOUND_1 + 1);

        public static bool in_bounds_x(int x)
        {
            return x > X_BOUND_1 && x < X_BOUND_2;
        }

        public static bool in_bounds_y(int y)
        {
            return y > Y_BOUND_1 && y < Y_BOUND_2;
        }


        // Returns true if inside the area the player can move and dig (ie exclusive).
        public static bool in_bounds(int x, int y)
        {
            return x > X_BOUND_1 && x < X_BOUND_2 && y > Y_BOUND_1 && y < Y_BOUND_2;
        }

        // Returns true if inside the area the player can map (ie inclusive).
        // Note that terrain features should be in_bounds() leaving an outer
        // ring of rock to frame the level.
        public static bool map_bounds(int x, int y)
        {
            return x >= X_BOUND_1 && x <= X_BOUND_2 && y >= Y_BOUND_1 && y <= Y_BOUND_2;
        }

        public static bool in_bounds(Vector2Int p)
        {
            return in_bounds(p.x, p.y);
        }

        public static bool map_bounds(Vector2Int p)
        {
            return map_bounds(p.x, p.y);
        }

        // Determines if the coordinate is within bounds of an LOS array.
        public static bool show_bounds(Vector2Int p)
        {
            return p.x >= 0 && p.x < Los.ENV_SHOW_DIAMETER
                   && p.y >= 0 && p.y < Los.ENV_SHOW_DIAMETER;
        }

    }
}
