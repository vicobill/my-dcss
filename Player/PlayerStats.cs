using Sirenix.OdinInspector.Demos.RPGEditor;
using Unity.Mathematics;
using UnityEngine;

namespace Hmls.Gameplay
{

    internal enum StatDescType
    {
        SD_NAME, SD_LOSS,
        SD_DECREASE, SD_INCREASE,
        NUM_STAT_DESCS
    }

    public enum StatType
    {
        STAT_STR, STAT_INT, STAT_DEX, STAT_CON, STAT_CHA, STAT_WIS,
        NUM_STATS,
        STAT_ALL,
        STAT_RANDOM
    }


    public partial class Player // stat
    {
        public int stat(StatType s, bool nonneg, bool innate_only)
        {
            int val = Mathf.Min(base_stats[s] + _stat_modifier(s, innate_only),StatType.MAX_STAT_VALUE);
            return nonneg ? Mathf.Max(val, 0) : val;
        }

        public int strength(bool nonneg)
        {
            return stat(StatType.STAT_STR, nonneg, false);
        }


        public int intel(bool nonneg)
        {
            return stat(StatType.STAT_INT, nonneg, false);
        }

        public int dex(bool nonneg)
        {
            return stat(StatType.STAT_DEX, nonneg, false);
        }

        int innate_stat(stat_type s)
        {
            return you.stat(s, false, true);
        }
    }
}
