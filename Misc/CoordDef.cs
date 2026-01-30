using UnityEngine;

namespace Hmls.Gameplay
{
    public static class Vector2IntEx
    {
        public static void set(ref this Vector2Int self, int x, int y)
        {
            self.x = x;
            self.y = y;
        }

        public static void reset(ref this Vector2Int self)
        {
            self.x = 0;
            self.y = 0;
        }

        public static int rdist(in this Vector2Int self)
        {
            int abs_x = Mathf.Abs(self.x);
            int abs_y = Mathf.Abs(self.y);
            return abs_x > abs_y ? abs_x : abs_y;
        }

        public static bool origin(in this Vector2Int self)
        {
            return self.x == 0 && self.y == 0;
        }

        public static bool zero(in this Vector2Int self)
        {
            return origin(self);
        } 
    }
}
