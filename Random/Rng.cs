using System.Collections.Generic;
using UnityEngine;

namespace Hmls.Gameplay
{

    public enum RngType
    {
        Gameplay, UI, SystemSpecific, Spare2, Spare3, LevelGen,
        NUM_RNGS = LevelGen + (int)EBranchType.NUM_BRANCHES,
        SUB_GENERATOR,
        ASSERT_NO_RNG
    }



    public static class Rng
    {
        static List<PcgRng> _global_state = new List<PcgRng>((int)RngType.NUM_RNGS);

        static RngType _generator = RngType.Gameplay;

        static PcgRng _sub_generator;

        public static List<ulong> get_states()
        {
            List<ulong> result = new();
            foreach (var rng in _global_state)
            {
                result.Add(rng.count);
            }
            return result;
        }

        public static T random_choose<T>(T first, params T[] rest)
        {
            int index = random2(1 + rest.Length);
            if (index == 0)
                return first;
            else
                return rest[index];
        }

        // [0,max)
        public static int random2(int max)
        {
            if (max <= 1)
                return 0;
            return (int)current_generator().get_bounded_uint32((uint)max);
        }

        public static PcgRng current_generator()
        {
            var ret = get_generator(_generator);
            return ret;
        }
        public static PcgRng get_generator(RngType rng_type)
        {
            if (rng_type == RngType.SUB_GENERATOR)
                return _sub_generator;
            else
                return _global_state[(int)_generator];
        }

        public static uint get_uint32() => current_generator().get_uint32();

        public static uint peek_uint32()
        {
            var tmp = current_generator();
            return tmp.peek_uint32();
        }


        public static ulong get_uint64() => current_generator().get_uint64();

        public static ulong peek_uint64()
        {
            var tmp = current_generator();
            return tmp.peek_uint64();
        }

        static void _do_seeding(PcgRng master)
        {
            for (int i = 0; i < _global_state.Count; i++)
            {
                ulong init_state = master.get_uint64();
                ulong seq = master.get_uint64();
                _global_state[i] = new PcgRng(init_state, seq);
            }
        }

        public static void seed(ulong seed)
        {
            var master = new PcgRng(seed);
            _do_seeding(master);
        }

        public static int b2i(this bool b) => b ? 1 : 0;
        public static int toint(this bool b) => b2i(b);
        public static bool i2b(this int i) => i != 0;
        public static bool tobool(this int i) => i2b(i);
        public static bool tobool(this uint i) => i!=0;
        

        // Calculates num/den and randomly adds one based on the remainder.
        // [floor(num/den), ceil(num/den)]
        public static int div_rand_round(int num, int den)
        {
            int rem = num % den;
            if (rem != 0)
                return (num / den) + b2i(random2(den) < rem);
            else
                return num / den;
        }

        public static int div_round_up(int num, int den)
        {
            return num / den + b2i(num % den != 0);
        }

        // Divides and rounds to *nearest* int, so 1.5 gets rounded up to 2 but 1.49 is
        // rounded down to 1. (I was amazed this function did not already exist in the
        // entire crawl codebase. Or did I just miss an obvious way? -mumra)
        public static int div_round_near(int num, int den)
        {
            int rem = num % den;
            return num / den + b2i(rem >= den / 2);
        }

        // random2avg() returns same mean value as random2() but with a lower variance
        // never use with rolls < 2 as that would be silly - use random2() instead {dlb}
        // [0, max)
        public static int random2avg(int max, int rolls)
        {
            int sum = random2(max);

            for (int i = 0; i < (rolls - 1); i++)
                sum += random2(max + 1);

            return sum / rolls;
        }

        public static int random2min(int max, int rolls)
        {
            int res = random2(max);
            for (int i = 0; i < (rolls - 1); i++)
                res = Mathf.Min(res, random2(max));

            return res;
        }

        public static int random2max(int ran, int rolls)
        {
            int res = random2(ran);
            for (int i = 0; i < (rolls - 1); i++)
                res = Mathf.Max(res, random2(ran));

            return res;
        }


       public static bool one_chance_in(int a_million)
        {
            return random2(a_million) == 0;
        }

        public static bool x_chance_in_y(int x, int y)
        {
            if (x <= 0)
                return false;

            if (x >= y)
                return true;

            return random2(y) < x;
        }


    }
}
