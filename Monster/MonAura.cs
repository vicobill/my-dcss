using System;

namespace Hmls.Gameplay
{
    public enum EnchAuraType
    {
        AURA_NO,            // Not from an aura effect
        AURA_FRIENDLY,      // From a friendly aura effect
        AURA_HOSTILE,       // From a hostile aura effect
    };

    public static class MonAura
    {

        public static bool mons_has_aura(Monster mon);
        public static bool mons_has_aura_of_type(Monster mon, EEnchantType type);
        public static bool mons_has_aura_of_type(Monster mon, EDurationType type);

        public static bool aura_is_active(Monster affected, EEnchantType type);
        public static bool aura_is_active_on_player(string player_key);

        public static void mons_update_aura(Monster mon);
    }

    // TODO: 配置
    internal struct MonAuraData
    {
        internal EMonsterType mon_source;
        internal EEnchantType ench_type;
        internal int base_duration;
        internal bool is_hostile;
        internal EDurationType dur_type;
        internal string player_key;
        internal Func<bool, Actor /*targ*/, Monster /*source*/> valid_target;
        internal Action<Monster> player_msg;
        internal bool adjacent_only;
    }
}
