namespace Hmls.Gameplay
{
    public struct DiceDef
    {
        public static DiceDef zero = new DiceDef(0,0);
        public int num, size;

        public DiceDef(int n, int s)
        {
            num = n;size = s;
        }


        public int roll()
        {
            return roll_dice(num, size);
        }

        // [num, num*size]
        public static int roll_dice(int pNum ,int pSize)
        {
            int ret = 0;

            // If num <= 0 or size <= 0, then we'll just return the default
            // value of zero. This is good behaviour in that it will be
            // appropriate for calculated values that might be passed in.
            if (pNum > 0 && pSize > 0)
            {
                ret += pNum;     // since random2() is zero based

                for (int i = 0; i < pNum; i++)
                    ret += Rng.random2(pSize);
            }

            return ret;
        }


        public static DiceDef calc_dice(int num_dice, int max_damage, bool random)
        {
            DiceDef ret = new DiceDef(num_dice, 0);

            if (num_dice <= 1)
            {
                ret.num = 1;
                ret.size = max_damage;
            }
            else if (max_damage <= num_dice)
            {
                ret.num = max_damage;
                ret.size = 1;
            }
            else if (random)
                ret.size = Rng.div_rand_round(max_damage, num_dice);
            else
                ret.size = max_damage / num_dice; // round down

            return ret;
        }
    }
}
