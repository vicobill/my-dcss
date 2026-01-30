using System;

namespace Hmls.Gameplay
{

    public enum EArmourType
    {


        ARM_ROBE, // order of mundane armour matters to _upgrade_body_armour
        ARM_FIRST_MUNDANE_BODY = ARM_ROBE,
        ARM_LEATHER_ARMOUR,
        ARM_RING_MAIL,
        ARM_SCALE_MAIL,
        ARM_CHAIN_MAIL,
        ARM_PLATE_ARMOUR,
        ARM_LAST_MUNDANE_BODY = ARM_PLATE_ARMOUR,

        ARM_CRYSTAL_PLATE_ARMOUR,


        ARM_CLOAK,

        ARM_SCARF,



        ARM_CAP,

        ARM_HAT,
        ARM_HELMET,

        ARM_GLOVES,

        ARM_BOOTS,

        ARM_BUCKLER, // order of shields matters
        ARM_FIRST_SHIELD = ARM_BUCKLER,
        ARM_KITE_SHIELD,
        ARM_TOWER_SHIELD,
        ARM_LAST_SHIELD = ARM_TOWER_SHIELD,

        ARM_ORB,




        ARM_ANIMAL_SKIN,


        ARM_TROLL_HIDE,

        ARM_TROLL_LEATHER_ARMOUR,


        ARM_FIRE_DRAGON_HIDE,

        ARM_FIRE_DRAGON_ARMOUR,

        ARM_ICE_DRAGON_HIDE,

        ARM_ICE_DRAGON_ARMOUR,

        ARM_STEAM_DRAGON_HIDE,

        ARM_STEAM_DRAGON_ARMOUR,

        ARM_ACID_DRAGON_HIDE,

        ARM_ACID_DRAGON_ARMOUR,

        ARM_STORM_DRAGON_HIDE,

        ARM_STORM_DRAGON_ARMOUR,

        ARM_GOLDEN_DRAGON_HIDE,

        ARM_GOLDEN_DRAGON_ARMOUR,

        ARM_SWAMP_DRAGON_HIDE,

        ARM_SWAMP_DRAGON_ARMOUR,

        ARM_PEARL_DRAGON_HIDE,

        ARM_PEARL_DRAGON_ARMOUR,

        ARM_SHADOW_DRAGON_ARMOUR,
        ARM_QUICKSILVER_DRAGON_ARMOUR,



        ARM_CENTAUR_BARDING,

        ARM_BARDING,


        ARM_SHADOW_DRAGON_HIDE,
        ARM_QUICKSILVER_DRAGON_HIDE,

        NUM_ARMOURS

    }

    public enum EArmourPropertyType
    {
        PARM_AC,
        PARM_EVASION,
    };
    public enum EBrandType // item_def.special
    {
        SPWPN_FORBID_BRAND = -1,
        SPWPN_NORMAL,
        SPWPN_FLAMING,
        SPWPN_FREEZING,
        SPWPN_HOLY_WRATH,
        SPWPN_ELECTROCUTION,

        SPWPN_ORC_SLAYING,
        SPWPN_DRAGON_SLAYING,

        SPWPN_VENOM,
        SPWPN_PROTECTION,
        SPWPN_DRAINING,
        SPWPN_SPEED,
        SPWPN_HEAVY,

        SPWPN_FLAME,   // ranged, only
        SPWPN_FROST,   // ranged, only

        SPWPN_VAMPIRISM,
        SPWPN_PAIN,
        SPWPN_ANTIMAGIC,
        SPWPN_DISTORTION,

        SPWPN_REACHING,
        SPWPN_RETURNING,

        SPWPN_CHAOS,

        SPWPN_EVASION,
        MAX_GHOST_BRAND = SPWPN_EVASION,




        SPWPN_CONFUSE, // XXX not a real weapon brand, only for Confusing Touch

        SPWPN_PENETRATION,
        SPWPN_REAPING,
        SPWPN_SPECTRAL,
        SPWPN_REBUKE,
        SPWPN_VALOUR,
        SPWPN_ENTANGLING,
        SPWPN_SUNDERING,
        SPWPN_CONCUSSION,
        SPWPN_DEVIOUS,

        // From this point on save compat is irrelevant.
        NUM_REAL_SPECIAL_WEAPONS,

        SPWPN_ACID,    // acid bite and Punk


        SPWPN_WEAKNESS,  // Weakness Stinger
        SPWPN_VULNERABILITY, // Demonic Touch
        SPWPN_FOUL_FLAME, // Pan lords and Brilliance
        SPWPN_DEBUG_RANDART,
        NUM_SPECIAL_WEAPONS,
    };

    public enum ECorpseType
    {
        CORPSE_BODY,
        CORPSE_SKELETON,
    };
    public enum EHandsReqdType { HANDS_ONE, HANDS_TWO }


    public enum EJewelleryType
    {

        RING_REGENERATION,

        RING_PROTECTION,
        RING_FIRST_RING = RING_PROTECTION,
        RING_PROTECTION_FROM_FIRE,
        RING_POISON_RESISTANCE,
        RING_PROTECTION_FROM_COLD,
        RING_STRENGTH,
        RING_SLAYING,
        RING_SEE_INVISIBLE,
        RING_RESIST_CORROSION,

        RING_ATTENTION,
        RING_TELEPORTATION,

        RING_EVASION,

        RING_SUSTAIN_ATTRIBUTES,

        RING_STEALTH,
        RING_DEXTERITY,
        RING_INTELLIGENCE,
        RING_WIZARDRY,
        RING_MAGICAL_POWER,
        RING_FLIGHT,
        RING_POSITIVE_ENERGY,
        RING_WILLPOWER,

        RING_FIRE,
        RING_ICE,
        RING_TELEPORT_CONTROL,

        NUM_RINGS,                         //   keep as last ring; should not overlap
                                           //   with amulets!
                                           // RINGS after num_rings are for unique types for artefacts
                                           //   (no non-artefact version).
                                           // Currently none.
                                           // XXX: trying to add one doesn't actually work


        AMU_RAGE = 35,
        AMU_FIRST_AMULET = AMU_RAGE,
        AMU_HARM,
        AMU_ACROBAT,

        AMU_MANA_REGENERATION,

        AMU_THE_GOURMAND,
        AMU_CONSERVATION,
        AMU_CONTROLLED_FLIGHT,
        AMU_INACCURACY,

        AMU_NOTHING,
        AMU_GUARDIAN_SPIRIT,
        AMU_FAITH,
        AMU_REFLECTION,
        AMU_REGENERATION,
        AMU_WILDSHAPE,
        AMU_CHEMISTRY,
        AMU_DISSIPATION,

        NUM_JEWELLERY
    };

    public enum EMiscItemType
    {

        MISC_BOTTLED_EFREET,
        MISC_FAN_OF_GALES,
        MISC_LAMP_OF_FIRE,
        MISC_STONE_OF_TREMORS,
        MISC_BUGGY_LANTERN_OF_SHADOWS,

        MISC_HORN_OF_GERYON,
        MISC_BOX_OF_BEASTS,

        MISC_CRYSTAL_BALL_OF_ENERGY,
        MISC_BUGGY_EBONY_CASKET,

        MISC_LIGHTNING_ROD,


        MISC_DECK_OF_ESCAPE,
        MISC_FIRST_DECK = MISC_DECK_OF_ESCAPE,
        MISC_DECK_OF_DESTRUCTION,
        MISC_DECK_OF_DUNGEONS,
        MISC_DECK_OF_SUMMONING,
        MISC_DECK_OF_WONDERS,
        MISC_DECK_OF_PUNISHMENT,
        MISC_DECK_OF_WAR,
        MISC_DECK_OF_CHANGES,
        MISC_DECK_OF_DEFENCE,
        MISC_LAST_DECK = MISC_DECK_OF_DEFENCE,

        MISC_RUNE_OF_ZOT,


        MISC_QUAD_DAMAGE, // Sprint only

        MISC_PHIAL_OF_FLOODS,
        MISC_SACK_OF_SPIDERS,
        MISC_ZIGGURAT,

        MISC_PHANTOM_MIRROR,

        MISC_DECK_OF_ODDITIES,
        MISC_XOMS_CHESSBOARD,

        MISC_TIN_OF_TREMORSTONES,
        MISC_CONDENSER_VANE,
        MISC_GRAVITAMBOURINE,
        MISC_SHOP_VOUCHER,

        NUM_MISCELLANY,
        MISC_DECK_UNKNOWN = NUM_MISCELLANY,
    };



    public enum EMissileType
    {
        MI_DART,

        MI_NEEDLE,
        MI_ARROW,
        MI_BOLT,

        MI_JAVELIN,

        MI_STONE,
        MI_LARGE_ROCK,

        MI_SLING_BULLET,

        MI_THROWING_NET,
        MI_BOOMERANG,


        MI_SLUG,


        NUM_MISSILES,
    };

    public enum ERuneType
    {
        RUNE_SWAMP,
        RUNE_SNAKE,
        RUNE_SHOALS,
        RUNE_SLIME,
        RUNE_ELF, // only used in sprints
        RUNE_VAULTS,
        RUNE_TOMB,

        RUNE_DIS,
        RUNE_GEHENNA,
        RUNE_COCYTUS,
        RUNE_TARTARUS,

        RUNE_ABYSSAL,

        RUNE_DEMONIC,

        // order must match monsters
        RUNE_MNOLEG,
        RUNE_LOM_LOBON,
        RUNE_CEREBOV,
        RUNE_GLOORX_VLOQ,

        RUNE_SPIDER,
        RUNE_FOREST, // only used in sprints
        NUM_RUNE_TYPES
    };

    // Order roughly matches branch_type.
    public enum EGemType
    {
        GEM_DUNGEON,

        GEM_ORC,

        GEM_ELF,
        GEM_LAIR,
        GEM_SWAMP,
        GEM_SHOALS,
        GEM_SNAKE,
        GEM_SPIDER,
        GEM_SLIME,
        GEM_VAULTS,
        GEM_CRYPT,
        GEM_TOMB,
        GEM_DEPTHS,
        GEM_ZOT,
        NUM_GEM_TYPES
    };

    public enum EScrollType
    {
        SCR_IDENTIFY,
        SCR_TELEPORTATION,
        SCR_FEAR,
        SCR_NOISE,

        SCR_REMOVE_CURSE,

        SCR_SUMMONING,
        SCR_ENCHANT_WEAPON,
        SCR_ENCHANT_ARMOUR,
        SCR_TORMENT,

        SCR_RANDOM_USELESSNESS,
        SCR_CURSE_WEAPON,
        SCR_CURSE_ARMOUR,

        SCR_IMMOLATION,
        SCR_BLINKING,
        SCR_REVELATION,
        SCR_FOG,
        SCR_ACQUIREMENT,

        SCR_ENCHANT_WEAPON_II,

        SCR_BRAND_WEAPON,

        SCR_RECHARGING,
        SCR_ENCHANT_WEAPON_III,
        SCR_HOLY_WORD,

        SCR_VULNERABILITY,
        SCR_SILENCE,
        SCR_AMNESIA,

        SCR_CURSE_JEWELLERY,

        SCR_POISON,
        SCR_BUTTERFLIES,
        NUM_SCROLLS
    };

    // Be sure to update _debug_acquirement_stats and str_to_ego to match.
    public enum ESpecialArmourType
    {
        SPARM_FORBID_EGO = -1,
        SPARM_NORMAL,

        SPARM_RUNNING,

        SPARM_FIRE_RESISTANCE,
        SPARM_COLD_RESISTANCE,
        SPARM_POISON_RESISTANCE,

        SPARM_CORROSION_RESISTANCE,

        SPARM_SEE_INVISIBLE,
        SPARM_INVISIBILITY,
        SPARM_STRENGTH,
        SPARM_DEXTERITY,
        SPARM_INTELLIGENCE,
        SPARM_PONDEROUSNESS,
        SPARM_FLYING,
        SPARM_WILLPOWER,
        SPARM_PROTECTION,
        SPARM_STEALTH,
        SPARM_RESISTANCE,
        SPARM_POSITIVE_ENERGY,
        SPARM_ARCHMAGI,

        SPARM_REFLECTION,
        SPARM_SPIRIT_SHIELD,
        SPARM_HURLING,

        SPARM_JUMPING,

        SPARM_REPULSION,

        SPARM_CLOUD_IMMUNE,

        SPARM_HARM,
        SPARM_SHADOWS,
        SPARM_RAMPAGING,
        SPARM_INFUSION,
        SPARM_LIGHT,
        SPARM_RAGE,
        SPARM_MAYHEM,
        SPARM_GUILE,
        SPARM_ENERGY,
        SPARM_SNIPING,
        SPARM_ICE,
        SPARM_FIRE,
        SPARM_AIR,
        SPARM_EARTH,
        SPARM_ARCHERY,
        SPARM_COMMAND,
        SPARM_DEATH,
        SPARM_RESONANCE,
        SPARM_PARRYING,
        SPARM_GLASS,
        SPARM_PYROMANIA,
        SPARM_STARDUST,
        SPARM_MESMERISM,
        SPARM_ATTUNEMENT,
        NUM_REAL_SPECIAL_ARMOURS,
        NUM_SPECIAL_ARMOURS,
    };

    // Be sure to update _str_to_ego to match.
    public enum ESpecialMissileType // to separate from weapons in general {dlb}
    {
        SPMSL_FORBID_BRAND = -1,
        SPMSL_NORMAL,
        SPMSL_FLAME,
        SPMSL_FROST,
        SPMSL_POISONED,
        SPMSL_CURARE,                      // Needle-only brand

        SPMSL_RETURNING,

        SPMSL_CHAOS,

        SPMSL_PENETRATION,

        SPMSL_DISPERSAL,

        SPMSL_EXPLODING,
        SPMSL_STEEL,

        SPMSL_SILVER,

        SPMSL_PARALYSIS,                   // dart only from here on
        SPMSL_SLOW,
        SPMSL_SLEEP,
        SPMSL_CONFUSION,
        SPMSL_SICKNESS,

        SPMSL_FRENZY,                      // Datura
        SPMSL_BLINDING,                    // Atropa
        SPMSL_DISJUNCTION,
        NUM_REAL_SPECIAL_MISSILES,
        NUM_SPECIAL_MISSILES = NUM_REAL_SPECIAL_MISSILES,
    };

    public enum ESpecialRingType // jewellery env.item[].special values
    {
        SPRING_RANDART = 200,
        SPRING_UNRANDART = 201,
    };

    public enum EStaveType
    {

        STAFF_WIZARDRY,
        STAFF_POWER,

        STAFF_FIRE,
        STAFF_FIRST_STAFF = STAFF_FIRE,
        STAFF_COLD,
        STAFF_ALCHEMY,

        STAFF_ENERGY,

        STAFF_NECROMANCY,
        STAFF_CONJURATION,

        STAFF_ENCHANTMENT,
        STAFF_SUMMONING,

        STAFF_AIR,
        STAFF_EARTH,

        STAFF_CHANNELLING,

        NUM_STAVES,
    };


    public enum ERodType
    {
        ROD_LIGHTNING,
        ROD_SWARM,
        ROD_IGNITION,
        ROD_CLOUDS,
        ROD_DESTRUCTION,
        ROD_INACCURACY,
        ROD_WARDING,
        ROD_SHADOWS,
        ROD_IRON,
        ROD_VENOM,
        NUM_RODS,
    };


    public enum EWeaponType
    {
        WPN_CLUB,
        WPN_WHIP,

        WPN_HAMMER,

        WPN_MACE,
        WPN_FLAIL,
        WPN_MORNINGSTAR,

        WPN_SPIKED_FLAIL,

        WPN_DIRE_FLAIL,
        WPN_EVENINGSTAR,
        WPN_GREAT_MACE,

        WPN_DAGGER,
        WPN_QUICK_BLADE,
        WPN_SHORT_SWORD,
        WPN_RAPIER,

        WPN_FALCHION,
        WPN_LONG_SWORD,
        WPN_SCIMITAR,
        WPN_GREAT_SWORD,

        WPN_HAND_AXE,
        WPN_WAR_AXE,
        WPN_BROAD_AXE,
        WPN_BATTLEAXE,
        WPN_EXECUTIONERS_AXE,

        WPN_SPEAR,
        WPN_TRIDENT,
        WPN_HALBERD,
        WPN_GLAIVE,
        WPN_BARDICHE,


        WPN_BLOWGUN,


        WPN_HAND_CANNON,

        WPN_ARBALEST,

        WPN_TRIPLE_CROSSBOW,


        WPN_SHORTBOW,

        WPN_ORCBOW,

        WPN_LONGBOW,


        WPN_SLING,


        WPN_DEMON_WHIP,
        WPN_GIANT_CLUB,
        WPN_GIANT_SPIKED_CLUB,

        WPN_DEMON_BLADE,
        WPN_DOUBLE_SWORD,
        WPN_TRIPLE_SWORD,

        WPN_DEMON_TRIDENT,

        WPN_PARTISAN,

        WPN_SCYTHE,


        WPN_STAFF,          // Just used for the weapon stats for magical staves.
        WPN_QUARTERSTAFF,
        WPN_LAJATANG,


        WPN_BLESSED_FALCHION,
        WPN_BLESSED_LONG_SWORD,
        WPN_BLESSED_SCIMITAR,
        WPN_BLESSED_GREAT_SWORD,

        WPN_EUDEMON_BLADE,

        WPN_BLESSED_DOUBLE_SWORD,
        WPN_BLESSED_TRIPLE_SWORD,

        WPN_SACRED_SCOURGE,
        WPN_TRISHULA,


        WPN_FUSTIBALUS,

        WPN_CUTLASS,

        NUM_WEAPONS,

        // special cases
        WPN_UNARMED,
        WPN_UNKNOWN,
        WPN_RANDOM,
        WPN_VIABLE,
    };

    public enum EWeaponPropertyType
    {
        PWPN_DAMAGE,
        PWPN_HIT,
        PWPN_SPEED,
        PWPN_ACQ_WEIGHT,
    };

    [Flags]
    public enum EVorpalDamageType
    {
        // These are the types of damage a weapon can do. You can set more
        // than one of these.
        DAM_BASH = 0x0000,       // non-melee weapon blugeoning
        DAM_BLUDGEON = 0x0001,       // crushing
        DAM_SLICE = 0x0002,       // slicing/chopping
        DAM_PIERCE = 0x0004,       // stabbing/piercing
        DAM_WHIP = 0x0008,       // whip slashing
        DAM_MAX_TYPE = DAM_WHIP,

        // These were used for vorpal weapon descriptions, many years ago.
        // You shouldn't set more than one of these.
        DVORP_NONE = 0x0000,       // used for non-melee weapons
        DVORP_CRUSHING = 0x1000,
        DVORP_SLICING = 0x2000,
        DVORP_PIERCING = 0x3000,
        DVORP_CHOPPING = 0x4000,       // used for axes
        DVORP_SLASHING = 0x5000,       // used for whips

        DVORP_CLAWING = 0x6000,       // claw damage
        DVORP_TENTACLE = 0x7000,       // tentacle damage

        // These are shortcuts to tie vorpal/damage types for easy setting...
        // as above, setting more than one vorpal type is trouble.
        DAMV_NON_MELEE = DVORP_NONE | DAM_BASH,            // launchers
        DAMV_CRUSHING = DVORP_CRUSHING | DAM_BLUDGEON,
        DAMV_SLICING = DVORP_SLICING | DAM_SLICE,
        DAMV_PIERCING = DVORP_PIERCING | DAM_PIERCE,
        DAMV_CHOPPING = DVORP_CHOPPING | DAM_SLICE,
        DAMV_SLASHING = DVORP_SLASHING | DAM_WHIP,

        DAM_MASK = 0x0fff,       // strips vorpal specification
        DAMV_MASK = 0xf000,       // strips non-vorpal specification
    };

    public enum EWandType
    {
        WAND_FLAME,

        WAND_FROST_REMOVED,
        WAND_SLOWING_REMOVED,
        WAND_HASTING_REMOVED,
        WAND_MAGIC_DARTS_REMOVED,
        WAND_HEAL_WOUNDS_REMOVED,

        WAND_PARALYSIS,

        WAND_FIRE_REMOVED,
        WAND_COLD_REMOVED,
        WAND_CONFUSION_REMOVED,
        WAND_INVISIBILITY_REMOVED,

        WAND_DIGGING,
        WAND_ICEBLAST,

        WAND_TELEPORTATION_REMOVED,
        WAND_LIGHTNING_REMOVED,

        WAND_POLYMORPH,
        WAND_CHARMING,
        WAND_ACID,

        WAND_RANDOM_EFFECTS_REMOVED,

        WAND_MINDBURST,

        WAND_CLOUDS_REMOVED,
        WAND_SCATTERSHOT_REMOVED,

        WAND_LIGHT,
        WAND_QUICKSILVER,
        WAND_ROOTS,
        WAND_WARPING,
        NUM_WANDS
    };


    public enum EFoodType
    {
        FOOD_RATION,
        FOOD_BREAD_RATION,
        FOOD_PEAR,
        FOOD_APPLE,
        FOOD_CHOKO,
        FOOD_ROYAL_JELLY,   // was: royal jelly
        FOOD_UNUSED, // was: royal jelly and/or pizza
        FOOD_FRUIT,  // was: snozzcumber
        FOOD_PIZZA,
        FOOD_APRICOT,
        FOOD_ORANGE,
        FOOD_BANANA,
        FOOD_STRAWBERRY,
        FOOD_RAMBUTAN,
        FOOD_LEMON,
        FOOD_GRAPE,
        FOOD_SULTANA,
        FOOD_LYCHEE,
        FOOD_BEEF_JERKY,
        FOOD_CHEESE,
        FOOD_SAUSAGE,
        FOOD_CHUNK,
        FOOD_AMBROSIA,
        NUM_FOODS
    };


    public enum EItemSetType
    {
        ITEM_SET_HEX_WANDS,
        ITEM_SET_BEAM_WANDS,
        ITEM_SET_BLAST_WANDS,
        ITEM_SET_ALLY_SCROLLS,
        ITEM_SET_AREA_MISCELLANY,
        ITEM_SET_ALLY_MISCELLANY,
        ITEM_SET_CONTROL_MISCELLANY,
        NUM_ITEM_SET_TYPES
    };

    public enum ETalismanType
    {
        TALISMAN_QUILL,
        TALISMAN_MAW,
        TALISMAN_SERPENT,
        TALISMAN_BLADE,
        TALISMAN_STATUE,
        TALISMAN_DRAGON,
        TALISMAN_DEATH,
        TALISMAN_STORM,
        TALISMAN_PROTEAN,
        TALISMAN_VAMPIRE,
        TALISMAN_RIMEHORN,
        TALISMAN_SPIDER,
        TALISMAN_HIVE,
        TALISMAN_AQUA,
        TALISMAN_SPHINX,
        TALISMAN_WEREWOLF,
        TALISMAN_INKWELL,
        TALISMAN_FORTRESS,
        TALISMAN_SCARAB,
        TALISMAN_MEDUSA,
        TALISMAN_EEL,
        TALISMAN_SPORE,
        NUM_TALISMANS,
    };

    public enum EBaubleType
    {
        BAUBLE_FLUX,
        NUM_BAUBLES,
    };

    public enum ESpecialGizmoType
    {
        SPGIZMO_NORMAL,
        SPGIZMO_SPELLMOTOR,
        SPGIZMO_GADGETEER,
        SPGIZMO_REVGUARD,
        SPGIZMO_AUTODAZZLE,
        NUM_GIZMOS,
    };



}
