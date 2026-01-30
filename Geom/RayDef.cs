using UnityEngine;

namespace Hmls.Gameplay
{


    public struct RayDef
    {
        public Ray2 r;
        public bool on_corner;
        public int cycle_idx;

        public RayDef()
        {
            r = new Ray2();
            on_corner = false;
            cycle_idx = -1;
        }

        public RayDef(Ray2 r, bool on_corner, int cycle_idx)
        {
            this.r = r;
            this.on_corner = on_corner;
            this.cycle_idx = cycle_idx;
        }

        public RayDef(Ray2 r)
        {
            this.r = r;
            on_corner = false;
            cycle_idx = -1;
        }

        public CoordDef pos()
        {
            // TODO:
        }

        public bool advance()
        {

        }

        public void bounce(ReflectGrid rg)
        {

        }

        public void nudge_inside()
        {

        }

        public void regress()
        {

        }

        public bool is_valid()
        {
            return math.isfinite(r.start.x) && math.isfinite(r.start.y)
           && math.isfinite(r.dir.x) && math.isfinite(r.dir.y)
           && (on_corner && is_corner(r.start) && bad_corner(r)
               || !on_corner && in_diamond_int(r.start));
        }

        internal static Grid2 diamonds = new Grid2(new Line2Seq(1,1,0.5f,1),
        new Line2Seq(1,-1,0.5f,1));


    }
}
