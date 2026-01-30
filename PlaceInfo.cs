using System;

namespace Hmls.Gameplay
{

    class PlaceInfo
    {
        public EBranchType branch;

        public uint num_visits;
        public uint levels_seen;

        public uint mon_kill_exp;
        public uint[] mon_kill_num = new uint[(int)EKilllCategory.KC_NCATEGORIES];

        public int turns_total;
        public int turns_explore;
        public int turns_travel;
        public int turns_interlevel;
        public int turns_resting;
        public int turns_other;

        public int elapsed_total;
        public int elapsed_explore;
        public int elapsed_travel;
        public int elapsed_interlevel;
        public int elapsed_resting;
        public int elapsed_other;

        public:
    PlaceInfo();

        bool is_global() const;

        void assert_validity() const;

        const string short_name() const;

        const PlaceInfo &operator += (const PlaceInfo &other);
    const PlaceInfo &operator -= (const PlaceInfo &other);
    PlaceInfo operator +(const PlaceInfo &other) const;
        PlaceInfo operator -(const PlaceInfo &other) const;
    };

    class LevelXPInfo
    {
        public:
    LevelId level;

        uint32_t non_vault_xp;
        uint32_t non_vault_count;
        uint32_t vault_xp;
        uint32_t vault_count;

        public:
    LevelXPInfo();
        LevelXPInfo(const LevelId &level);

    bool is_global() const;

        void assert_validity() const;

        const LevelXPInfo &operator += (const LevelXPInfo &other);
    const LevelXPInfo &operator -= (const LevelXPInfo &other);
    LevelXPInfo operator +(const LevelXPInfo &other) const;
        LevelXPInfo operator -(const LevelXPInfo &other) const;
    };

}
