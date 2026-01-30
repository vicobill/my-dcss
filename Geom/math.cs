namespace Unity.Mathematics
{
    public  static  class math
    {
        public static uint isqrt(uint a)
        {
            uint rem = 0, root = 0;
            for (int i = 0; i < 16; ++i)
            {
                root <<= 1;
                rem = (rem << 2) + (a >> 30);
                a <<= 2;
                if (++root <= rem)
                    rem -= root++;
                else
                    root--;
            }
            return root >> 1;


        }

        public static int isqrt_ceil(int x)
        {
            if (x <= 0)
                return 0;
            return isqrt(x - 1) + 1;
        }

        public static int iround(double d)
        {
            return (int)(math.round(d));
        }

        public static int ifloor(double d)
        {
            int r = iround(d);
            if (is_zero(d - r))
            return r;

        return _ifloor(d);
        }
        static int _ifloor(double d)
        {
            return (int)math.floor(d);
        }

        static bool is_zero(double d)
        {
            return x > -1e-6 && x < 1e-6;
        }
        public static int imin(int a, int b)
        {
            return a < b ? a : b;
        }
        public static int imax(int a, int b)
        {
            return a > b ? a : b;
        }

        public static bool is_integral(double d)
        {
            return is_zero(d - math.round(d));
        }


    }
}
