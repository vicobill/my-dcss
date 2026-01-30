using System;
using System.Collections.Generic;

namespace Hmls.Gameplay
{

    [Flags]
    public enum BranchFlags
    {
        None = 0,
        // Can't be magic mapped or remembered.
        NoMap,
        Islanded,// May have isolated zones with no stairs.
        NoXLevelTravel,// Can't cross-level travel to or from it.
        NoItems, // Branch gets no random items.
        DangerousEnd, // bottom level is more dangerous than normal
        Spotty,// Connect vaults with more open paths, not hallways.
        NoShafts,// Don't generate random shafts.
        Fullymap// Fully map floors on entry, no explore traps, piety or healing.
    }

    public enum BranchNoise
    {
        Normal, Quiet, Loud,
    }

    public class Branch
    {

        public const int DEFAULT_MON_DIE_SIZE = 12;
        public const int HELL_MON_DIE_SIZE = 6;

        public EBranchType id;
        public EBranchType parent_branch;
        public int mindepth, maxdepth;
        public int numlevels;
        public int absdepth;

        public BranchFlags branch_flags;
        public EDungeonFeatureType entry_stairs, exit_stairs, escape_feature;

        public string shortname, longname, abbrevname, entry_message;

        public byte floor_color, rock_color;
        public int travel_shortcut;

        public List<ERuneType> runes;

        public BranchNoise ambient_noise;
        public int mon_die_size;
        public List<EBranchType> descent_parents;
        public HashSet<string> uniq_map_tags;

    }

    public static class Branches
    {
        public const int BRANCH_NOISE_AMOUNT = 6;
        public static List<Branch> branches = new List<Branch>((int)EBranchType.NUM_BRANCHES);
        public static List<LevelId> brentry = new List<LevelId>((int)EBranchType.NUM_BRANCHES);
        public static List<int> brdepth = new List<int>((int)EBranchType.NUM_BRANCHES);
        public static List<int> branch_bribe = new List<int>((int)EBranchType.NUM_BRANCHES);
        public static EBranchType root_branch;

        public static Branch your_branch()
        {
            return branches[G.you.where_are_you];
        }

        public static bool at_branch_bottom()
        {
            return brdepth[G.you.where_are_you] == G.you.depth;
        }
        public static bool is_hell_subbranch(EBranchType branch)
        {
            return branch >= EBranchType.BRANCH_FIRST_HELL
          && branch <= EBranchType.BRANCH_LAST_HELL
          && branch != EBranchType.BRANCH_VESTIBULE; // XX not needed?
        }
        public static bool is_hell_branch(EBranchType branch)
        {
            return is_hell_subbranch(branch) || branch == EBranchType.BRANCH_VESTIBULE;
        }

        static EBranchType[] logical_branch_order = new EBranchType[]
        {
    EBranchType.BRANCH_DUNGEON,
    EBranchType.BRANCH_TEMPLE,
    EBranchType.BRANCH_LAIR,
    EBranchType.BRANCH_SWAMP,
    EBranchType.BRANCH_SHOALS,
    EBranchType.BRANCH_SNAKE,
    EBranchType.BRANCH_SPIDER,
    EBranchType.BRANCH_SLIME,
    EBranchType.BRANCH_ORC,
    EBranchType.BRANCH_ELF,
    EBranchType.BRANCH_DWARF,
    EBranchType.BRANCH_VAULTS,
    EBranchType.BRANCH_BLADE,
    EBranchType.BRANCH_FOREST,
    EBranchType.BRANCH_CRYPT,
    EBranchType.BRANCH_TOMB,
    EBranchType.BRANCH_DEPTHS,
    EBranchType.BRANCH_VESTIBULE,
    EBranchType.BRANCH_DIS,
    EBranchType.BRANCH_GEHENNA,
    EBranchType.BRANCH_COCYTUS,
    EBranchType.BRANCH_TARTARUS,
    EBranchType.BRANCH_ZOT,
    EBranchType.BRANCH_ABYSS,
    EBranchType.BRANCH_PANDEMONIUM,
    EBranchType.BRANCH_ZIGGURAT,
    EBranchType.BRANCH_LABYRINTH,
    EBranchType.BRANCH_BAZAAR,
    EBranchType.BRANCH_TROVE,
    EBranchType.BRANCH_SEWER,
    EBranchType.BRANCH_OSSUARY,
    EBranchType.BRANCH_BAILEY,
    EBranchType.BRANCH_ICE_CAVE,
    EBranchType.BRANCH_VOLCANO,
    EBranchType.BRANCH_WIZLAB,
    EBranchType.BRANCH_DESOLATION,
    EBranchType.BRANCH_GAUNTLET,
    EBranchType.BRANCH_ARENA,
    EBranchType.BRANCH_CRUCIBLE,
    EBranchType.BRANCH_NECROPOLIS,
        }

static EBranchType[] danger_branch_order = new EBranchType[]
{
    EBranchType.BRANCH_TEMPLE,
    EBranchType.BRANCH_BAZAAR,
    EBranchType.BRANCH_TROVE,
    EBranchType.BRANCH_ARENA,
    EBranchType.BRANCH_DUNGEON,
    EBranchType.BRANCH_SEWER,
    EBranchType.BRANCH_OSSUARY,
    EBranchType.BRANCH_BAILEY,
    EBranchType.BRANCH_LAIR,
    EBranchType.BRANCH_NECROPOLIS,
    EBranchType.BRANCH_GAUNTLET,
    EBranchType.BRANCH_ICE_CAVE,
    EBranchType.BRANCH_VOLCANO,
    EBranchType.BRANCH_ORC,
    EBranchType.BRANCH_SWAMP,
    EBranchType.BRANCH_SHOALS,
    EBranchType.BRANCH_SNAKE,
    EBranchType.BRANCH_SPIDER,
    EBranchType.BRANCH_VAULTS,
    EBranchType.BRANCH_ELF,
    EBranchType.BRANCH_CRYPT,
    EBranchType.BRANCH_DESOLATION,
    EBranchType.BRANCH_ABYSS,
    EBranchType.BRANCH_CRUCIBLE,
    EBranchType.BRANCH_WIZLAB,
    EBranchType.BRANCH_SLIME,
    EBranchType.BRANCH_DEPTHS,
    EBranchType.BRANCH_VESTIBULE,
    EBranchType.BRANCH_ZOT,
    EBranchType.BRANCH_PANDEMONIUM,
    EBranchType.BRANCH_TARTARUS,
    EBranchType.BRANCH_GEHENNA,
    EBranchType.BRANCH_COCYTUS,
    EBranchType.BRANCH_DIS,
    EBranchType.BRANCH_TOMB,
    EBranchType.BRANCH_ZIGGURAT,
    EBranchType.BRANCH_DWARF,
    EBranchType.BRANCH_BLADE,
    EBranchType.BRANCH_FOREST,
    EBranchType.BRANCH_LABYRINTH,
}

const int number_of_branch_swap_pairs = 2;
        static EBranchType[,] swap_branches = new EBranchType[,]
        {
    { EBranchType.BRANCH_SHOALS, EBranchType.BRANCH_SWAMP },
    { EBranchType.BRANCH_SPIDER, EBranchType.BRANCH_SNAKE },
        };
        public static bool is_random_subbranch(EBranchType branch)
        {
            for (int i = 0; i < number_of_branch_swap_pairs; i++)
            {
                for (int j = 0; j < 2; j++)
                {
                    if (branch == swap_branches[i][j])
                        return true;
                }
            }

            return false;
        }

        static bool testbits(ulong flags, ulong test)
        {
            return (flags & test) == test;
        }
        public static bool is_connected_branch(Branch branch)
        {
            return !testbits(branch.branch_flags, BranchFlags.NoXLevelTravel);
        }
        public static bool is_connected_branch(EBranchType branch)
        {
            return is_connected_branch(branches[branch]);
        }
        public static bool is_connected_branch(LevelId place)
        {
            return is_connected_branch(place.branch);
        }
        public static bool branch_has_rune(EBranchType branch)
        {
            return branches[branch].runes._NotEmpty();
        }
        public static LevelId current_level_parent()
        {
            if (G.you.level_stack._NotEmpty())
                return G.you.level_stack.Last().id;
            return Travel.find_up_level(LevelId.current());
        }

        public static EBranchType branch_by_abbrevname(string branch, EBranchType err = EBranchType.NUM_BRANCHES)
        {
            foreach (var e in branches)
            {
                if (e.abbrevname == branch)
                    return e.id;
            }
            return err;
        }
        public static EBranchType branch_by_shortname(string branch)
        {
            foreach (var e in branches)
            {
                if (e.shortname == branch)
                    return e.id;
            }
            return EBranchType.NUM_BRANCHES;
        }

        public static int ambient_noise(EBranchType branch = you.where_are_you)
        {
            switch (branches[branch].ambient_noise)
            {
                case BranchNoise.Normal: return 0;
                case BranchNoise.Quiet: return -BRANCH_NOISE_AMOUNT;
                case BranchNoise.Loud: return BRANCH_NOISE_AMOUNT;
                default: return 0;
            }
        }

        public static EBranchType get_branch_at(CoordDef pos)
        {
            return LevelId.current().get_next_level_id(pos).branch;
        }
        public static bool branch_is_unfinished(EBranchType branch)
        {
            if (branch == EBranchType.BRANCH_DWARF
            || branch == EBranchType.BRANCH_FOREST
            || branch == EBranchType.BRANCH_BLADE
            || branch == EBranchType.BRANCH_LABYRINTH)
            {
                return true;
            }

            return false;
        }

        public static EBranchType parent_branch(EBranchType branch)
        {
            if (brentry[branch].is_valid())
                return brentry[branch].branch;
            return branches[branch].parent_branch;
        }
        public static List<EBranchType> descent_parents(EBranchType branch)
        {
            return branches[branch].descent_parents;
        }

        public static string branch_noise_desc(EBranchType br)
        {
            string desc;
            int noise = ambient_noise(br);
            if (noise != 0)
            {
                desc = "This branch is ";
                if (noise > 0)
                    desc += "noisy: sounds don't travel as far here.";
                else
                    desc += "unnaturally silent: sounds travel farther here.";
            }

            return desc;
        }
        public static string branch_rune_desc(EBranchType br, bool remaining_only)
        {
            string desc;
            List<string> rune_names = new();

            foreach (var rune in branches[br].runes)
                if (!(remaining_only && G.you.runes[rune]))
                    rune_names.Add(ItemSys.rune_type_name(rune));

            if (rune_names._NotEmpty())
            {
                string suffix = rune_names.Count > 1 ? "runes" : "rune";
                desc = $"This branch contains the {rune_names.Join(',')} {suffix} of Zot.";

            }

            return desc;
        }
        public static EBranchType rune_location(rune_type rune)
        {
            foreach (var e in branches)
            {
                if (e.runes.Contains(rune))
                    return e.id;
            }
            return EBranchType.NUM_BRANCHES;
        }

        public static List<EBranchType> random_choose_disabled_branches()
        {
            List<EBranchType> disabled_branch = new();

            for (int i = 0; i < number_of_branch_swap_pairs; ++i)
            {
                disabled_branch.Add(swap_branches[i][Rng.random_choose(0, 1)]);
            }

            if (G.crawl_state.game_is_descent())
            {
                disabled_branch.Add(EBranchType.BRANCH_TEMPLE);
                disabled_branch.Add(EBranchType.BRANCH_TOMB);
                you.props[OperationTypes.DESCENT_WATER_BRANCH_KEY] = Rng.random_choose(EBranchType.BRANCH_SWAMP, EBranchType.BRANCH_SHOALS);
                you.props[OperationTypes.DESCENT_POIS_BRANCH_KEY] = Rng.random_choose(EBranchType.BRANCH_SPIDER, EBranchType.BRANCH_SNAKE);
            }

            return disabled_branch;

        }

        const string VAULTS_LOCKED_KEY = "LOCKED_VAULTS_ENTRANCE";
        public static bool vaults_is_locked()
        {
            return G.you.props.exists(VAULTS_LOCKED_KEY);
        }
        public static void lock_vaults()
        {
            G.you.props.set(VAULTS_LOCKED_KEY, true);
        }
        public static void unlock_vaults()
        {
            G.you.props.remove(VAULTS_LOCKED_KEY);
        }


    }
}
