namespace Hmls.Gameplay
{
    public struct RectDef
    {
        CoordDef min,max;

        public RectDef(CoordDef min, CoordDef max)
        {
            this.min = min;
            this.max = max;
        }

        public bool contains(CoordDef p)
        {
            return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y;
        }

        public RectDef intersect(RectDef other)
        {
            RectDef res = new();

            res.min.x = math.max(min.x, other.min.x);
            res.min.y = math.max(min.y, other.min.y);
            res.max.x = math.min(max.x, other.max.x);
            res.max.y = math.min(max.y, other.max.y);

            return res;
        }
    }
}
