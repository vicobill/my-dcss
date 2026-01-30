namespace Hmls.Gameplay
{
      public enum StatType
    {
        STAT_STR, STAT_INT, STAT_DEX, STAT_CON, STAT_CHA, STAT_WIS,
        NUM_STATS,
        STAT_ALL,
        STAT_RANDOM
    }

    public enum StatDescType
    {
        SD_NAME, SD_LOSS, SD_DECREASE, SD_INCREASE, NUM_STAT_DESCS
    }

    public static class Stats
    {
        public static void modify_stat(StatType which_stat,int amount,bool suppress_msg)
        {
            if (amount == 0)
            return;

            if (which_stat == StatType.STAT_RANDOM)
            {
                which_stat = (StatType)Random.Range(0, (int)StatType.NUM_STATS);
            }


            if (!suppress_msg)
            {
                var msgchn = amount > 0 ? MsgChannelType.MSGCH_INTRINSIC_GAIN : MsgChannelType.MSGCH_WARN;
                string statdesc = stat_desc(which_stat, amount > 0 ? StatDescType.SD_INCREASE : StatDescType.SD_DECREASE);
                Mpr.mprf(msgchn, $"You feel {statdesc}");
            }

            G.you.base_stats[which_stat] += amount;

            _handle_stat_change(which_stat);
        }

        static void _handle_stat_change(StatType stat)
        {
            bool waszero = G.you.attribute[AttrType.ATTR_STAT_ZERO] & (1 << (int)stat);
            int val = G.you.stat(stat);

            if (val <= 0 && !waszero)
            {

            }
        }
    }
}
