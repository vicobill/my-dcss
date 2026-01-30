namespace Hmls.Gameplay
{
    public struct CoordDef
    {
        public int x;
        public int y;
        public CoordDef(int x, int y)
        {
            this.x = x;
            this.y = y;
        }
        public CoordDef()
        {
            this.x = 0;
            this.y = 0;
        }

        public void set(int x, int y)
        {
            this.x = x;
            this.y = y;
        }

        public void reset()
        {
            set(0,0);
        }

        public int distance_from(CoordDef b)
        {
            return (b - this).rdist;
        }

        public static bool operator ==(CoordDef a, CoordDef b)
        {
            return a.x == b.x && a.y == b.y;
        }

        public static bool operator !=(CoordDef a, CoordDef b)
        {
            return a.x != b.x || a.y != b.y;
        }

        public static bool operator <(CoordDef a, CoordDef b)
        {
            return a.x < b.x || (a.x == b.x && a.y < b.y);
        }

        public static bool operator >(CoordDef a, CoordDef b)
        {
            return a.x > b.x || (a.x == b.x && a.y > b.y);
        }

        public static bool operator <=(CoordDef a ,CoordDef b)
        {
            return a == b || a < b;
        }

        public static bool operator >=(CoordDef a, CoordDef b)
        {
            return a == b || a > b;
        }

        public static CoordDef operator -(CoordDef a, CoordDef b)
        {
            return new CoordDef(a.x - b.x, a.y - b.y);
        }
        public static CoordDef operator +(CoordDef a, CoordDef b)
        {
            return new CoordDef(a.x + b.x, a.y + b.y);
        }
        public static CoordDef operator +(CoordDef a, int offset)
        {
            return new CoordDef(a.x + offset, a.y + offset);
        }
        public static CoordDef operator -(CoordDef a, int offset)
        {
            return new CoordDef(a.x - offset, a.y - offset);
        }
        public static CoordDef operator *(CoordDef a, int mul)
        {
            return new CoordDef(a.x * mul, a.y * mul);
        }
        public static CoordDef operator /(CoordDef a, int div)
        {
            return new CoordDef(a.x / div, a.y / div);
        }

        public CoordDef sgn()
        {
            return new CoordDef(Mathf.Sign(x), Mathf.Sign(y));
        }

        public int abs()
        {
            return x*x+y*y;
        }

        public int rdist()
        {
            return math.abs(x) > math.abs(y) ? math.abs(x) : math.abs(y);
        }

        public bool origin()
        {
            return !x && !y;
        }

        public bool zero()
        {
            return origin();
        }

        public bool equals(int x,int y)
        {
            return this.x == x && this.y == y;
        }

        public CoordDef clamped(in CoordDef t1, in CoordDef br)
        {
            return new CoordDef(math.clamp(x, t1.x, br.x), math.clamp(y, t1.y, br.y));
        }

        public CoordDef clamped((CoordDef,CoordDef) range)
        {
            return clamped(range.Item1, range.Item2);
        }


        public override string ToString()
        {
            return $"({x},{y})";
        }

        public static CoordDef zero = new CoordDef(0, 0);
    }
}
