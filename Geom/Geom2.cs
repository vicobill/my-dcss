using System.Numerics;

namespace Hmls.Gameplay
{
    public struct Form
    {
        float a, b;
        public Form(float a, float b)
        {
            this.a = a;
            this.b = b;
        }

        public float with(Vector2 v)
        {
            return a * v.x + b * v.y;
        }
    }

    public struct Ray2
    {
        public Vector2 start,dir;

        public Ray2(float x0, float y0, float x1, float y1) : this(new Vector2(x0, y0), new Vector2(x1, y1)){}
        public Ray2(Vector2 start, Vector2 dir)
        {
            this.start = start;
            this.dir = dir;
        }

        public Vector2 shoot(float t)
        {
            return start + t * dir;
        }

        public void advance(float t)
        {
            start = shoot(t);
        }

        public bool to_grid(in Grid2 g,bool half)
        {
            bool corner = false;
            float t = 0;
            if (is_parallel(dir, g.ls1.f))
            t = nextintersect(this,g.ls2);
            else if (is_parallel(dir, g.ls2.f))
            t = nextintersect(this, g.ls1);
            else
            {
                float r = nextintersect(this, g.ls1);
                float s = nextintersect(this, g.ls2);
                t = math.min(r, s);
                corner = Math.double_is_zero(r - s);
                }
                advance(half?0.5f*t : t);
                return corner && !half;
        }

        public bool to_next_cell(in Grid2 g)
        {
            if(to_grid(g,false))
            return true;
            to_grid(g, true);
            return false;
        }

    }

    public struct Line2
    {
        public Form f;
        public float val;

        public Line2(float a, float b, float val)
        {
            f = new Form(a, b);
            this.val = val;
        }
    }

    public struct Line2Seq
    {
        public Form f;
        public float offset;
        public float dist;

        public Line2Seq(float a, float b, float offset, float dist)
        {
            f = new Form(a, b);
            this.offset = offset;
            this.dist = dist;
        }

        public float index(Vector2 v)
        {
            return (f.with(v) - offset)/dist;
        }
    }

    public struct Grid2
    {
        public Line2 ls1, ls2;

        public Grid2(float a1, float b1, float val1, float a2, float b2, float val2)
        {
            ls1 = new Line2(a1, b1, val1);
        }
    }

    public static class Geom2
    {
        public float intersect(Ray2 r, Line2 l )
        {
            float fp = l.f.with(r.start);
            float fd = l.f.with(r.dir);
            float t = (l.val - fp) / fd;
            return t;
        }

        public float nextintersect(Ray2 r, Line2Seq ls)
        {
            float fp = ls.f.with(r.start);
            float fd = ls.f.with(r.dir);
            float a = (fp - ls.offset) / ls.dist;
            float k = (ls.dist * fs) > 0 ? Mathf.Ceil(a) : Mathf.Floor(a);
            if (k - a == 0)
            {
                k += (ls.dist * fd > 0 ? 1 : -1);
            }
            float t = (k- a) * ls.dist / fd;
            return t;
        }

        public bool is_parallel(Vector2 a, Form f)
        {
            return f.with(v) == 0;
        }

        public Vector2 reflect(Vector2 v, Form f)
        {
            Vector2 normal = new Vector2(f.a, f.b);
            return v - 2 * f.with(v) / f.with(normal) * normal;
        }
    }
}
