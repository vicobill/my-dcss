using System;

namespace Hmls.Gameplay
{


    /// Properties of the monster class (other than resists/vulnerabilities).
    [Flags]
    public enum EMonClassFlags : ulong
    {
        M_NO_FLAGS = 0,

        /// monster eats doors
        M_EAT_DOORS = ((ulong)1 << 0),

        /// monster crashes through doors rather than opening
        M_CRASH_DOORS = ((ulong)1 << 1),

        /// monster flies all the time
        M_FLIES = ((ulong)1 << 2),

        /// monster is skilled fighter
        M_FIGHTER = ((ulong)1 << 3),

        /// do not give (unique) a wand
        M_NO_WAND = ((ulong)1 << 4),

        /// do not give a high tier wand
        M_NO_HT_WAND = ((ulong)1 << 5),

        /// is created invis
        M_INVIS = ((ulong)1 << 6),

        /// can see invis
        M_SEE_INVIS = ((ulong)1 << 7),

        /// can't be blinded
        M_UNBLINDABLE = ((ulong)1 << 8),

        /// uses talking code
        M_SPEAKS = ((ulong)1 << 9),

        /// monster is perma-confused,
        M_CONFUSED = ((ulong)1 << 10),

        /// monster is batty
        M_BATTY = ((ulong)1 << 11),

        /// monster can split
        M_SPLITS = ((ulong)1 << 12),

        /// monster dies a few turns after being hit
        M_FRAGILE = ((ulong)1 << 13),

        /// monster is stationary
        M_STATIONARY = ((ulong)1 << 14),

        /// monster is immune to webs
        M_WEB_IMMUNE = ((ulong)1 << 15),

        /// susceptible to cold; drainable by vampires, splashes blood when hit
        M_COLD_BLOOD = ((ulong)1 << 16),

        /// drainable by vampires, splashes blood when hit
        M_WARM_BLOOD = ((ulong)1 << 17),

        /// uses the 'ghost demon' struct to track stats varying per individual monster
        M_GHOST_DEMON = ((ulong)1 << 18),

        /// monster digs through rock
        M_BURROWS = ((ulong)1 << 19),

        /// monster passively applies an enchantment in LoS of itself
        M_HAS_AURA = ((ulong)1 << 20),

        /// monster is a unique
        M_UNIQUE = ((ulong)1 << 21),

        /// Passive acid splash when hit.
        M_ACID_SPLASH = ((ulong)1 << 22),

        /// gets various archery boosts
        M_ARCHER = ((ulong)1 << 23),

        /// is insubstantial
        M_INSUBSTANTIAL = ((ulong)1 << 24),

        /// wields two weapons at once
        M_TWO_WEAPONS = ((ulong)1 << 25),

        /// has extra-fast regeneration
        M_FAST_REGEN = ((ulong)1 << 26),

        /// cannot regenerate
        M_NO_REGEN = ((ulong)1 << 27),

        /// uses male pronouns
        M_MALE = ((ulong)1 << 28),

        /// uses female pronouns
        M_FEMALE = ((ulong)1 << 29),

        /// boneless corpses
        M_NO_SKELETON = ((ulong)1 << 30),

        /// worth 0 xp
        M_NO_EXP_GAIN = ((ulong)1 << 31),

        /// can do damage when attacked in melee
        M_SPINY = ((ulong)1 << 32),

        // Prefers not to move closer to its foe if it's already in range to cast
        // spells against it.
        M_CAUTIOUS = ((ulong)1 << 33),

        /// not a valid polymorph target (but can be polymorphed)
        M_NO_POLY_TO = ((ulong)1 << 34),

        /// An ancestor granted by Hepliaklqana
        M_ANCESTOR = ((ulong)1 << 35),

        // Was M_ALWAYS_NAMED and before that M_ALWAYS_CORPSE
        // ((ulong)1<<36),

        /// prefer ranged attacks over melee
        M_PREFER_RANGED = ((ulong)1 << 37),

        M_REMNANT = ((ulong)1 << 38),

        /// can survive without breathing; immune to asphyxiation and Mephitic Cloud
        M_UNBREATHING = ((ulong)1 << 39),

        /// not fully coded; causes a warning
        M_UNFINISHED = ((ulong)1 << 40),

        M_HERD = ((ulong)1 << 41),

        // has a double-sized tile
        M_TALL_TILE = ((ulong)1 << 42),

        // If summoned, will disappear whenever the player leaves the floor, whether
        // made by the player or something else.
        M_UNSTABLE = ((ulong)1 << 43),

        /// tries to maintain LOS/2 range from its target
        M_MAINTAIN_RANGE = ((ulong)1 << 44),

        /// flesh is not usable for making zombies
        M_NO_ZOMBIE = ((ulong)1 << 45),

        /// cannot be placed by any means, even in the arena, etc.
        M_CANT_SPAWN = ((ulong)1 << 46),

        /// derived undead can't be randomly generated
        M_NO_GEN_DERIVED = ((ulong)1 << 47),

        /// Is a priest regardless of whether they have priest spells
        M_PRIEST = ((ulong)1 << 48),

        /// Monster name always starts with "the ". Only works on uniques.
        M_NAME_THE = ((ulong)1 << 49),

        //((ulong)1<<50),

        /// monster is an invulnerable projectile with momentum-based homing
        /// movement
        M_PROJECTILE = ((ulong)1 << 51),

        /// monster is an "avatar" (no independent attacks, only support)
        M_AVATAR = ((ulong)1 << 52),

        //((ulong)1<<53),

        /// monster is a pseudo-projectile or manifestation of a spell effect (eg:
        /// foxfires or ball lightnings) or otherwise not a 'full' monster for many
        /// purposes (eg: tentacle segments).
        M_PERIPHERAL = ((ulong)1 << 54),

        /// monster will never harm the player
        M_NO_THREAT = ((ulong)1 << 55),

        /// monster always receives a wand
        M_ALWAYS_WAND = ((ulong)1 << 56),

        /// uses they/them pronouns
        M_GENDER_NEUTRAL = ((ulong)1 << 57),

        /// is surrounded by a ring of clouds. Only one can be active at a time!
        M_THUNDER_RING = ((ulong)1 << 58),
        M_FIRE_RING = ((ulong)1 << 59),
        M_MIASMA_RING = ((ulong)1 << 60),

        // monster is made of liquid and is immune to webs, nets, and constriction
        M_AMORPHOUS = ((ulong)1 << 61),

        /// monster is immune to damage from outside of melee range
        M_WARDED = ((ulong)1 << 62),
    };


    /// Properties of specific monsters.
    [Flags]
    public enum EMonsterFlags : ulong
    {
        MF_NO_FLAGS = 0,
        /// no XP/piety from killing (even if the monster type would otherwise)
        MF_NO_REWARD = (1 << 0),
        /// monster skips next available action
        MF_JUST_SUMMONED = ((ulong)1 << 1),
        /// is following player through stairs
        MF_TAKING_STAIRS = ((ulong)1 << 2),

        //                      ((ulong)1<<3),

        /// Player has already seen monster
        MF_SEEN = ((ulong)1 << 4),
        /// A known shapeshifter.
        MF_KNOWN_SHIFTER = ((ulong)1 << 5),
        /// Monster that has been banished.
        MF_BANISHED = ((ulong)1 << 6),

        /// Never drops any items upon death
        MF_HARD_RESET = ((ulong)1 << 7),
        /// mirror to CREATED_FRIENDLY for neutrals
        MF_WAS_NEUTRAL = ((ulong)1 << 8),
        /// Saw player and attitude changed (or not); currently used for holy
        /// beings (good god worshippers -> neutral) orcs (Beogh worshippers
        /// -> friendly), and slimes (Jiyva worshippers -> neutral)
        MF_ATT_CHANGE_ATTEMPT = ((ulong)1 << 9),
        /// Was in view during previous turn.
        MF_WAS_IN_VIEW = ((ulong)1 << 10),

        /// Created as a member of a band (and not the leader)
        MF_BAND_FOLLOWER = ((ulong)1 << 11),
        /// Monter has been pacified
        MF_PACIFIED = ((ulong)1 << 12),
        /// Consider this monster to have MH_UNDEAD holiness, regardless
        /// of its actual type
        MF_FAKE_UNDEAD = ((ulong)1 << 13),

        MF_PENDING_REVIVAL = ((ulong)1 << 14),

        /// mname is a suffix.
        MF_NAME_SUFFIX = ((ulong)1 << 15),
        /// mname is an adjective (prefix).
        MF_NAME_ADJECTIVE = ((ulong)1 << 16),
        /// mname entirely replaces normal monster name.
        MF_NAME_REPLACE = MF_NAME_SUFFIX | MF_NAME_ADJECTIVE,
        /// Is a god gift.
        MF_GOD_GIFT = ((ulong)1 << 17),
        /// Is running away from player sanctuary
        MF_FLEEING_FROM_SANCTUARY = ((ulong)1 << 18),
        /// Is being killed with disintegration
        MF_EXPLODE_KILL = ((ulong)1 << 19),

        // These are based on the flags in monster class, but can be set for
        // monsters that are not normally fighters (in vaults).

        /// Monster is skilled fighter.
        MF_FIGHTER = ((ulong)1 << 20),
        /// Monster wields two weapons.
        MF_TWO_WEAPONS = ((ulong)1 << 21),
        /// Monster gets various archery boosts.
        MF_ARCHER = ((ulong)1 << 22),

        //((ulong)1<<23),
        //((ulong)1<<24),
        //((ulong)1<<25),

        /// This monster cannot regenerate.
        MF_NO_REGEN = ((ulong)1 << 26),

        /// mname should be treated with normal grammar, ie, prevent
        /// "You hit red rat" and other such constructs.
        MF_NAME_DESCRIPTOR = ((ulong)1 << 27),
        /// give this monster the definite "the" article, instead of the
        /// indefinite "a" article.
        MF_NAME_DEFINITE = ((ulong)1 << 28),
        /// living monster revived by a lost soul
        MF_SPECTRALISED = ((ulong)1 << 29),
        /// is a demonic_guardian
        MF_DEMONIC_GUARDIAN = ((ulong)1 << 30),
        /// mname should be used for corpses as well
        MF_NAME_SPECIES = ((ulong)1 << 31),
        /// mname replaces "zombie" etc.; use only for already zombified monsters
        MF_NAME_ZOMBIE = ((ulong)1 << 32),
        /// Player has been warned about this monster being nearby.
        MF_SENSED = ((ulong)1 << 33),
        /// mname should not be used for corpses
        MF_NAME_NOCORPSE = ((ulong)1 << 34),

        // MF_SEEN_RANGED     = ((ulong)1<<35), // was known to have a ranged attack

        /// this monster has been polymorphed.
        MF_POLYMORPHED = ((ulong)1 << 36),
        /// just got hibernated/slept
        MF_JUST_SLEPT = ((ulong)1 << 37),
        /// possibly got piety with TSO
        MF_TSO_SEEN = ((ulong)1 << 38),

        /// Part of an orc apostle band
        MF_APOSTLE_BAND = ((ulong)1 << 39),

        // Created as the leader of a band
        MF_BAND_LEADER = ((ulong)1 << 40),

        /// Will prefer not to approach enemies it's already in spellcast range of
        MF_CAUTIOUS = ((ulong)1 << 41),

        // Is abjurable and will disappear in a puff of smoke (or similar) when it
        // times out, rather than appearing to die physically.
        MF_ACTUAL_SUMMON = ((ulong)1 << 42),

        // Despite being temporarily created, will not expire upon its creator's
        // death (eg: ball lightning)
        MF_PERSISTS = ((ulong)1 << 43),

        /// Is a priest regardless of whether they have priest spells
        MF_PRIEST = ((ulong)1 << 44),

        /// Was created by a Boundless Tesseract
        MF_TESSERACT_SPAWN = ((ulong)1 << 45),

    };

    public static class MonFlags
    {



        public const EMonsterFlags MF_NAME_MASK = EMonsterFlags.MF_NAME_REPLACE;
        public const EMonsterFlags MF_MELEE_MASK = EMonsterFlags.MF_FIGHTER | EMonsterFlags.MF_TWO_WEAPONS
                                                | EMonsterFlags.MF_ARCHER;
        public const EMonsterFlags MF_ALL_NAMES = MF_NAME_MASK | EMonsterFlags.MF_NAME_DESCRIPTOR
                                               | EMonsterFlags.MF_NAME_DEFINITE | EMonsterFlags.MF_NAME_SPECIES
                                               | EMonsterFlags.MF_NAME_ZOMBIE | EMonsterFlags.MF_NAME_NOCORPSE;
    }
}
