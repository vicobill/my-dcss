using System.Diagnostics;

namespace Hmls.Gameplay
{

    public delegate int WeightFunc(int val);

    /*
 * It is assumed that start <= val < end are tight bounds, i.e.,
 * that start and end-1 have positive weights. This could be
 * changed if a reason turns up.
 */
    public struct RandomVar
    {
        private int start, end; // can take values with start <= val < end
        private List<int> weights;
        private int total;// sum of weights

        public RandomVar(int c)
        {
            start = c; end = c + 1;
            weights = new List<int>() { 1 };
            init();
        }
        public RandomVar(int s, int e, WeightFunc wf = null)
        {
            start = s; end = e;
            init_weights(wf);
            init();
        }
        public RandomVar(int s, int e, List<int> ws)
        {
            start = s; end = e;
            weights = ws;
            Debug.Assert(weights.Count == end - start);
            init();
        }

        public int weight(int val)
        {
            if (val < start || val >= end)
                return 0;
            return weights[val - start];
        }
        // evaluate the random variable
        public int roll()
        {
            return roll2val(Rng.random2(total));
        }

        public double expected()
        {
            double ev = 0;
            for (int i = start; i < end; ++i)
            {
                ev += i * weight(i) / (double)total;
            }
            return ev;
        }

        public int min() { return start; }
        public int max() { return end - 1; }

        protected void init_weights(WeightFunc wf)
        {
            weights = new List<int>();
            for (int v = start; v < end; ++v)
            {
                weights.Add(wf != null ? wf(v) : 1);
            }
        }

        // Sloppy algorithm to losslessly downscale weights
        protected void reduce_weights()
        {
            var primes = stackalloc int[] { 2, 3, 5, 7 };
            foreach (var p in primes)
            {
                while (weights_divisible_by(p))
                {
                    for (int i = 0; i < weights.Count; ++i)
                    {
                        weights[i] /= p;
                    }
                }
            }
        }
        protected void init()
        {
            reduce_weights();

            long sum = 0;
            for (int v = start; v < end; ++v)
            {
                sum += weight(v);
            }

            if (sum <= int.MaxValue)
                total = (int)sum;
            else
            {
                Debug.Assert(sum <= 256 * int.MaxValue);

                total = 0;

                int length = weights.Count;
                int first_nonzero = -1;
                int last_nonzero = -1;
                for (int i = 0; i < length; ++i)
                {
                    weights[i] /= 256;
                    total += weights[i];

                    if (first_nonzero < 0 && weights[i] > 0)
                        first_nonzero = i;

                    if (weights[i] > 0)
                        last_nonzero = i;
                }
                Debug.Assert(first_nonzero >= 0 && last_nonzero >= 0);

                // Weights that rounded to zero should be dropped.
                weights.RemoveRange(last_nonzero + 1, weights.Count - (last_nonzero + 1));
                weights.RemoveRange(0, first_nonzero);
                start += first_nonzero;
                end -= (length - last_nonzero - 1);
            }

            Debug.Assert(total > 0);
            Debug.Assert(weight(start) > 0);
            Debug.Assert(weight(end - 1) > 0);

        }
        protected int roll2val(int r)
        {
            Debug.Assert(r >= 0 && r < total);

            int v = start;
            int w = weight(v);
            while (r >= w)
            {
                v++;
                w += weight(v);
            }
            return v;
        }
        protected bool weights_divisible_by(int factor)
        {
            foreach (var w in weights)
            {
                if (w % factor != 0)
                    return false;
            }
            return true;
        }

        public static RandomVar operator +(in RandomVar a, in RandomVar b)
        {
            int s = a.min();
            s += b.min();// force a sequence point

            int e = a.min();
            e += b.max() + 1;

            var ws = ListEx.Cons<int>(e - s, 0);

            for (int vx = a.min(); vx <= a.max(); ++vx)
            {
                for (int vy = b.min(); vy <= b.max(); ++vy)
                {
                    weights[vx + vy - s] += a.weight(vx) * b.weight(vy);
                }
            }

            return new RandomVar(s, e, ws);
        }
        public static RandomVar operator -(in RandomVar a, in RandomVar b)
        {
            return a + negate(b);
        }
        public static RandomVar operator *(in RandomVar a, int d)
        {
            int s = a.min() * d;
            int e = a.max() * d + 1;
            var ws = ListEx.Cons<int>(e - s, 0);

            for (int v = a.min(); v <= a.max(); ++v)
            {
                ws[v * d - s] = a.weight(v);
            }
            return new RandomVar(s, e, ws);
        }

        public static RandomVar operator /(in RandomVar a, int d)
        {
            int s = a.min() / d;
            int e = a.max() / d + 1;
            var ws = ListEx.Cons<int>(e - s, 0);

            for (int v = a.min(); v <= a.max(); ++v)
            {
                ws[v / d - s] += a.weight(v);
            }

            return new RandomVar(s, e, ws);
        }

        public static RandomVar negate(in RandomVar a)
        {
            int s = -a.max();
            int e = -a.min() + 1;
            var ws = ListEx.Cons<int>(e - s, 0);
            for (int v = a.min(); v <= a.max(); ++v)
            {
                ws[-v - start] = a.weight(v);
            }
            return new RandomVar(s, e, ws);
        }
        public static RandomVar div_rand_round(in RandomVar a, int d)
        {
            if (d < 0)
                return negate(div_rand_round(a, -d));

            Debug.Assert(d != 0);

            int x_min1 = a.min();
            int x_min2 = a.min();
            int x_max1 = a.max();
            int x_max2 = a.max();
            int s = (x_min1 - (x_min2 < 0 ? d - 1 : 0)) / d;
            int e = (x_max1 + (x_max2 > 0 ? d - 1 : 0)) / d + 1;
            var ws = ListEx.Cons<int>(e - s, 0);

            for (int v = a.min(); v <= a.max(); ++v)
            {
                int rem = Math.Abs(v % d);
                ws[v / d - start] += a.weight(v) * (d - rem);
                if (rem != 0)
                {
                    ws[v / d + Math.Sign(v) - start] += a.weight(v) * rem;
                }
            }
            return new RandomVar(s, e, ws);
        }

        public static RandomVar Max(in RandomVar x, in RandomVar y)
        {
            int x_min = x.min();
            int y_min = y.min();
            int x_max = x.max();
            int y_max = y.max();
            int s = Math.Max(x_min, y_min);
            int e = Math.Max(x_max, y_max) + 1;
            var ws = ListEx.Cons<int>(e - s, 0);

            for (int vx = x.min(); vx <= x.max(); ++vx)
            {
                for (int vy = y.min(); vy <= y.max(); ++vy)
                {
                    ws[Math.Max(vx, vy) - s] += x.weight(vx) * y.weight(vy);
                }
            }
            return new RandomVar(s, e, ws);
        }
        public static RandomVar Min(in RandomVar a, in RandomVar b)
        {
            int x_min = x.min();
            int y_min = y.min();
            int x_max = x.max();
            int y_max = y.max();
            int s = Math.Min(x_min, y_min);
            int e = Math.Min(x_max, y_max) + 1;
            var ws = ListEx.Cons<int>(e - s, 0);

            for (int vx = x.min(); vx <= x.max(); ++vx)
            {
                for (int vy = y.min(); vy <= y.max(); ++vy)
                {
                    ws[Math.Min(vx, vy) - s] += x.weight(vx) * y.weight(vy);
                }
            }
            return new RandomVar(s, e, ws);
        }
        public static RandomVar roll_dice(int d, int n)
        {
            if (n <= 0)
                return new RandomVar(0);
            RandomVar rv = new RandomVar(0);
            for (int i = 0; i < d; ++i)
            {
                rv = rv + new RandomVar(1, n + 1);
            }
            return rv;
        }
        public static RandomVar random2(int n)
        {
            return new RandomVar(0, Math.Max(n, 1));
        }
    }
}
