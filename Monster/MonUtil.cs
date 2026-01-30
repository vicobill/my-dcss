using System.Reflection;
using UnityEngine;

namespace Hmls.Gameplay
{
    public struct MonAttackDef
    {
        public EAttackType type;
        public EAttackFlavour flavour;
        public int damage;
    }

    public struct MonEnergyUsage
    {
        public byte move;
        public byte swim;
        public byte attack;
        public byte missile; // Arrows/crossbows/etc
        public byte spell;

        public MonEnergyUsage(byte move, byte swim, byte attack, byte missile, byte spell)
        {
            this.move = move;
            this.swim = swim;
            this.attack = attack;
            this.missile = missile;
            this.spell = spell;
        }
        public static MonEnergyUsage DEFAULT_ENERGY = new MonEnergyUsage(10, 10, 10, 10, 10);

        public static MonEnergyUsage attack_cost(int cost, int sw = 10)
        {
            MonEnergyUsage me = DEFAULT_ENERGY;
            me.attack = (byte)cost;
            me.swim = (byte)sw;
            return me;
        }

        public static MonEnergyUsage missile_cost(int cost)
        {
            MonEnergyUsage me = DEFAULT_ENERGY;
            me.missile = (byte)cost;
            return me;
        }

        public static MonEnergyUsage swim_cost(int cost)
        {
            MonEnergyUsage me = DEFAULT_ENERGY;
            me.swim = (byte)cost;
            return me;
        }

        public static MonEnergyUsage move_cost(int mv, int sw = 10)
        {
            MonEnergyUsage me = DEFAULT_ENERGY;
            me.move = (byte)mv;
            me.swim = (byte)sw;
            return me;
        }

        public static MonEnergyUsage operator |(MonEnergyUsage l, MonEnergyUsage r)
        {
            MonEnergyUsage me;
            me.move = combine(l.move, r.move);
            me.swim = combine(l.swim, r.swim);
            me.attack = combine(l.attack, r.attack);
            me.missile = combine(l.missile, r.missile);
            me.spell = combine(l.spell, r.spell);
            return me;
        }

        public static bool operator ==(MonEnergyUsage l, MonEnergyUsage r)
        {
            return l.move == r.move
                   && l.swim == r.swim
                   && l.attack == r.attack
                   && l.missile == r.missile
                   && l.spell == r.spell;
        }

        public static bool operator !=(MonEnergyUsage l, MonEnergyUsage r)
        {
            return !(l == r);
        }
        private static byte combine(byte a, byte b, byte def = 10)
        {
            return b != def ? b : a;
        }
    }


    internal enum body_part_class_flags
    {
        BPART_INTERNAL = 1,
        BPART_EXTERNAL = 1 << 1,
        BPART_ANY = (BPART_INTERNAL | BPART_EXTERNAL),
    };

    public enum EMonTypeTileVariation
    {
        TVARY_NONE,   ///< fixed tile (or special case)
        TVARY_MOD,    ///< monster instances have fixed but random tiles
        TVARY_CYCLE,  ///< cycle through tileset with every redraw
        TVARY_RANDOM, ///< choose a random tile in set with every redraw
        TVARY_WATER,  ///< if in water, incr tile enum by 1 (merfolk &c)
    };

    /// Tiles display information for a monster type.
    public struct MonTypeTileInfo
    {
        public ulong @base; ///< The base tile for the monster type.
        public EMonTypeTileVariation variation; ///< How (and if) the tile should vary.
    };



    public struct MonsterEntry
    {
        public short mc;            // monster number

        public char basechar;
        public Color colour;
        public string name;

        public EMonClassFlags bitfields;
        public uint resists;

        // The monster's XP value.
        public int exp;
        // If true, exp is a multiplier used to calculate their XP; see
        // exp_value().
        public bool exp_is_mult;

        public EMonsterType genus,         // "team" the monster plays for
                     species;       // corpse type of the monster

        public EMonHolyType holiness;

        public short willpower;  // (positive sets value, negative is relative to hd)

        // max damage in a turn is total of these four?
        public MonAttackDef[] attack;// = new MonAttackDef[G.MAX_NUM_ATTACKS];

        /// Similar to player level; used for misc purposes.
        public int HD;
        /// Average hp; multiplied by 10 for precision.
        public int avg_hp_10x;

        public byte AC; // armour class
        public byte ev; // evasion
        public int sec;   // actually mon_spellbook_type
        public bool leaves_corpse;
        public EShoutType shouts;
        public EMonIntelType intel;
        public EHabitatType habitat;
        public byte speed;        // How quickly speed_increment increases
        public MonEnergyUsage energy_usage; // And how quickly it decreases
        public EMonItemuseType gmon_use;
        public uint size;
        public EMonBodyShape shape;
        public EGodType god;
        public MonTypeTileInfo tile;
        public ulong corpse_tile; // XXX: ideally this would be autogenerated...
    };

    enum EMonThreatLevelType
    {
        MTHRT_TRIVIAL,
        MTHRT_EASY,
        MTHRT_TOUGH,
        MTHRT_NASTY,
        MTHRT_UNDEF,
    };
}
