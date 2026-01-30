using Unity.Mathematics;

namespace Hmls.Gameplay
{

    public enum CircleType
    {
        C_CIRCLE,      // circle specified by pre-squared radius
        C_POINTY,      // circle with square radius r*r
        C_ROUND,       // circle with square radius r*r+1
        C_SQUARE,      // square with radius r
    }
    public struct CircleDef
    {
        private bool global_los_radius;
        private bool check_bounds;
        private CoordDef origin;
        private int radius;
        private int radius_sq;
        private RectDef bbox;
        private bool is_square;

        public CircleDef()
        {
            global_los_radius = true;
            check_bounds = false;
            origin = CoordDef.zero;
            init(Defines.LOS_RADIUS, CircleType.C_SQUARE);
        }

        public CircleDef(CoordDef origin, CircleDef bds)
        {
            global_los_radius = bds.global_los_radius;
            check_bounds = true;
            this.origin = origin;
            radius = bds.radius;
            radius_sq = bds.radius_sq;
            is_square = bds.is_square;
            init_bbox();
        }

        public CircleDef(int param, CircleType ctype)
        {
            global_los_radius = false;
            check_bounds = false;
            origin = CoordDef.zero;
            init(param, ctype);
        }

        public CircleDef(CoordDef origin, int param, CircleType ctype)
        {
            global_los_radius = false;
            check_bounds = true;
            this.origin = origin;
            init(param, ctype);
        }

        private void init(int param, CircleType ctype)
        {
            switch (ctype)
            {
                case CircleType.C_CIRCLE:
                    radius_sq = param;
                    radius = math.isqrt_ceil(radius_sq);
                    break;
                case CircleType.C_ROUND:
                    radius = param;
                    radius_sq = radius * radius + 1;
                    break;
                case CircleType.C_POINTY:
                    radius = param;
                    radius_sq = radius * radius;
                    break;
                case CircleType.C_SQUARE:
                    radius = param;
                    break;
                default:
                    break;
            }
            is_square = (ctype == C_SQUARE);
            init_bbox();
        }

        private void init_bbox()
        {
            bbox = new RectInt(origin - new float2(radius, radius), origin + new float2(radius, radius));
            if (check_bounds)
                bbox = bbox.intersect(Defines.RECT_MAP_BOUNDS);
        }

        public RectInt get_bbox() => bbox;
        public float2 get_center() => origin;
        public bool contains(float2 p)
        {
            if (!bbox.contains(p))
                return false;
            if (is_square)
            {
                int r = global_los_radius ? Los.get_los_radius() : radius;
                return (p - origin).rdist() <= r;
            }
            else
            {
                int los_radius = Los.get_los_radius();
                int r_sq = global_los_radius ? los_radius * los_radius + 1 : radius_sq;
                return (p - origin).abs() <= r_sq;
            }
        }

    }
}
