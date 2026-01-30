using UnityEngine;


namespace Hmls.Gameplay
{
    public struct RayDef
    {
        public Ray r;
        public bool on_corner;
        public int cycle_idx;

        public RayDef()
        {
            r = new Ray();
            on_corner = false;
            cycle_idx = -1;
        }

        public RayDef(Ray r)
        {
            this.r = r;
            on_corner = false;
            cycle_idx = -1;
        }

        public Vector2Int pos()
        {
            return new Vector2Int(Mathf.FloorToInt(r.start.x), Mathf.FloorToInt(r.start.y));
        }


        public bool advance() ;

        public void bounce(ReflectGrid rg);

        public void nudge_inside();

        public void regress();

        public bool _valid();
    }
}
