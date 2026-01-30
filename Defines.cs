namespace Hmls.Gameplay
{

    public enum ExtraMonsterIndexType
    {
        MAX_MONSTERS = 700,                  // max size of monster array {dlb}
        ANON_FRIENDLY_MONSTER = MAX_MONSTERS,// unknown/dead ally, for actor blaming
        YOU_FAULTLESS,                       // full xp but no penalty (reflection)
        NON_MONSTER  = 27000,                // no monster

        MHITNOT = NON_MONSTER,
        MHITYOU,
    }

    /// <summary>
    /// 游戏常量定义
    /// </summary>
    public static class G
    {
        public const int BASELINE_DELAY = 10;

        public const int LOS_RADIUS = 8, LOS_DEFAULT_RANGE=7;
        public const int LOS_MAX_RANGE = LOS_RADIUS;

        public const int
            MIN_COLS = 79,
            MIN_LINES = 24,
            MAX_GEAR = 52,
            MAX_GHOSTS = 127,
            MAX_NUM_ATTACKS = 4,
            PAN_MONS_ALLOC=10,
            MAX_MONS_ALLOC=20,
            MAX_SUBTYPES=60,
            MAX_ITEMS=2000,
            NON_ITEM = 27000;

        public const int GXM = 80, // max x-bound for level generation {dlb}
        GYM=70,// max y-bound for level generation {dlb}
        GDM = 105; // max distance on a map
        public const int INFINITE_DISTANCE = 30000;

         



    }
}
