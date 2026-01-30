namespace Hmls.Gameplay
{
    public static class MonEnchants
    {
        public const int INFINITE_DURATION = 30000;
        public const int MAX_ENCH_DEGREE_DEFAULT = 4;
        public const int MAX_ENCH_DEGREE_ABJURATION = 6;

        public const string
                SIMULACRUM_POWER_KEY = "simulacrum power",
                FROZEN_IN_FEAR_KEY = "mon_frozen_in_fear";

        public static void update_mons_cloud_ring(Monster mons);

        public static EEnchantType name_to_ench(string name);
        public static int summ_dur(int degree)
        {
            int aut = 0;

            if (degree >= 6)
                aut = 1000;
            if (degree >= 5)
                aut += 500;
            aut += 100 * Math.Min(4, degree);

            return Rng.fuzz_value(aut, 60, 40);
        }
    }
    public class MonEnchant
    {
        public EEnchantType ench;
        public int degree;
        public int duration, maxduration;
        public EKillCategory who;
        public uint source;
        public EnchAuraType ench_is_aura;


        public MonEnchant(EEnchantType e = EEnchantType.ENCH_NONE,
        Actor whose = null, int dur = 0, int deg = 0,
        EnchAuraType ench_is_aura = EnchAuraType.AURA_NO)
        {
            ench = e;
            degree = deg;
            duration = dur;
            maxduration = 0;
            this.ench_is_aura = ench_is_aura;

            if (whose != null)
            {
                who = whose.kill_alignment();
                source = whose.mid;
            }
            else
            {
                who = EKillCategory.KC_OTHER;
                source = 0;
            }

        }

        public EKillerType killer();

        public int kill_agent();

        public Actor agent();

        public override string ToString();

        public string kill_category_desc(EKillCategory kc);

        public void merge_killer(EKillCategory k, uint mid)
        {
            if (who >= k)
            {
                who = k;
                source = mid;
            }
        }


        public void cap_degree()
        {
            if (ench == EEnchantType.ENCH_SICK
            || ench == EEnchantType.ENCH_DRAINED
            || ench == EEnchantType.ENCH_DAZED)
                return;

            // Hard cap to simulate old enum behaviour, we should really throw this
            // out entirely.
              int max = (ench == EEnchantType.ENCH_SUMMON_TIMER) ?
                    MonEnchants.MAX_ENCH_DEGREE_ABJURATION : MonEnchants.MAX_ENCH_DEGREE_DEFAULT;
            if (degree > max)
                degree = max;
        }

        public void set_duration(Monster mons, MonEnchant added)
        {
            if (duration && !added)
                return;

            if (added && added.duration)
                duration += added.duration;
            else
                duration += calc_duration(mons, added);

            if (duration > maxduration)
                maxduration = duration;
        }

        public static bool operator <(MonEnchant a, MonEnchant b)
        {
            return a.ench < b.ench;
        }

        public static bool operator ==(MonEnchant a, MonEnchant b)
        {
            return a.ench == b.ench;
        }

        


        int modded_speed(Monster mons, int hdplus);

        int calc_duration(Monster mons, MonEnchant added);


    }
}
