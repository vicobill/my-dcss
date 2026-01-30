using System;

namespace Hmls.Gameplay
{
    [Flags]
    public enum EMonHolyType
    {
        MH_NONE = 0,
        MH_HOLY = 1 << 0,
        MH_NATURAL = 1 << 1,
        MH_UNDEAD = 1 << 2,
        MH_DEMONIC = 1 << 3,
        MH_NONLIVING = 1 << 4, // golems and other constructs
        MH_PLANT = 1 << 5,
        MH_LAST = MH_PLANT,
    }
}
