namespace Hmls.Gameplay
{
    public enum EEnchantType
    {
        ENCH_NONE = 0,
        ENCH_BERSERK,
        ENCH_HASTE,
        ENCH_MIGHT,
        ENCH_FATIGUE,        // Post-berserk fatigue.
        ENCH_SLOW,
        ENCH_FEAR,
        ENCH_CONFUSION,
        ENCH_INVIS,
        ENCH_POISON,

        ENCH_ROT,

        ENCH_SUMMON,
        ENCH_SUMMON_TIMER,
        ENCH_CORONA,
        ENCH_CHARM,
        ENCH_STICKY_FLAME,
        ENCH_GLOWING_SHAPESHIFTER,
        ENCH_SHAPESHIFTER,
        ENCH_TP,
        ENCH_SLEEP_WARY,

        ENCH_SUBMERGED,
        ENCH_SHORT_LIVED,

        ENCH_PARALYSIS,
        ENCH_SICK,

        ENCH_SLEEPY,         //   Monster can't wake until this wears off.

        ENCH_HELD,           //   Caught in a net.

        ENCH_OLD_BATTLE_FRENZY,
        ENCH_TEMP_PACIF,

        ENCH_PETRIFYING,
        ENCH_PETRIFIED,
        ENCH_LOWERED_WL,
        ENCH_SOUL_RIPE,
        ENCH_SLOWLY_DYING,

        ENCH_EAT_ITEMS,

        ENCH_AQUATIC_LAND,   // Water monsters lose hp while on land.

        ENCH_SPORE_PRODUCTION,
        ENCH_SLOUCH,

        ENCH_SWIFT,
        ENCH_TIDE,
        ENCH_FRENZIED,         // Berserk + changed attitude.
        ENCH_SILENCE,
        ENCH_AWAKEN_FOREST,
        ENCH_EXPLODING,

        ENCH_BLEED,

        ENCH_PORTAL_TIMER,
        ENCH_SEVERED,
        ENCH_ANTIMAGIC,

        ENCH_FADING_AWAY,
        ENCH_PREPARING_RESURRECT,

        ENCH_REGENERATION,
        ENCH_STRONG_WILLED,
        ENCH_MIRROR_DAMAGE,

        ENCH_MAGIC_ARMOUR,
        ENCH_FEAR_INSPIRING,

        ENCH_PORTAL_PACIFIED,

        ENCH_WITHDRAWN,
        ENCH_ATTACHED,
        ENCH_LIFE_TIMER,     // Minimum time demonic guardian must exist.

        ENCH_FLIGHT,
        ENCH_LIQUEFYING,
        ENCH_POLAR_VORTEX,

        ENCH_FAKE_ABJURATION,

        ENCH_DAZED,          // Dazed - briefly unable to act unless harmed.
        ENCH_MUTE,           // Silenced.
        ENCH_BLIND,          // Blind (everything is invisible).
        ENCH_DUMB,           // Stupefied (paralysis by a different name).
        ENCH_MAD,            // Confusion by another name.
        ENCH_SILVER_CORONA,  // Zin's silver light.
        ENCH_RECITE_TIMER,   // Was recited against.
        ENCH_INNER_FLAME,

        ENCH_OLD_ROUSED,

        ENCH_BREATH_WEAPON,  // timer for breathweapon/similar spam

        ENCH_DEATHS_DOOR,

        ENCH_ROLLING,        // Boulder Beetle in ball form

        ENCH_OZOCUBUS_ARMOUR,

        ENCH_WRETCHED,       // An abstract placeholder for monster mutations
        ENCH_SCREAMED,       // Starcursed scream timer
        ENCH_WORD_OF_RECALL, // Chanting word of recall
        ENCH_INJURY_BOND,

        ENCH_WATER_HOLD,     // Silence and asphyxiation damage

        ENCH_FLAYED,
        ENCH_HAUNTING,

        ENCH_RETCHING,

        ENCH_WEAK,
        ENCH_DIMENSION_ANCHOR,

        ENCH_AWAKEN_VINES,
        ENCH_CONTROL_WINDS,
        ENCH_WIND_AIDED,
        ENCH_SUMMON_CAPPED,  // Abjuring quickly because a summon cap was hit

        ENCH_TOXIC_RADIANCE,

        ENCH_GRASPING_ROOTS_SOURCE, // Not actually entangled, but entangling others

        ENCH_CONSTRICTED,
        ENCH_SPELL_CHARGED,
        ENCH_FIRE_VULN,
        ENCH_POLAR_VORTEX_COOLDOWN,
        ENCH_MERFOLK_AVATAR_SONG,
        ENCH_BARBS,

        ENCH_BUILDING_CHARGE,

        ENCH_POISON_VULN,

        ENCH_ICEMAIL,

        ENCH_AGILE,
        ENCH_FROZEN,

        ENCH_EPHEMERAL_INFUSION,

        ENCH_SIGN_OF_RUIN,

        ENCH_GRAND_AVATAR,

        ENCH_SAP_MAGIC,

        ENCH_SHROUD,

        ENCH_PHANTOM_MIRROR,
        ENCH_NEUTRAL_BRIBED,
        ENCH_FRIENDLY_BRIBED,
        ENCH_CORROSION,

        ENCH_GOLD_LUST,

        ENCH_DRAINED,
        ENCH_DEFLECT_MISSILES,

        ENCH_OLD_DEFLECT_MISSILES,
        ENCH_NEGATIVE_VULN,
        ENCH_CONDENSATION_SHIELD,

        ENCH_RESISTANCE,
        ENCH_HEXED,

        ENCH_BONE_ARMOUR,
        ENCH_CHANT_FIRE_STORM, // chanting the fire storm spell
        ENCH_CHANT_WORD_OF_ENTROPY, // chanting word of entropy
        ENCH_BRILLIANCE_AURA, // emanating a brilliance aura

        ENCH_EMPOWERED_SPELLS, // affected by above
        ENCH_GOZAG_INCITE,
        ENCH_PAIN_BOND, // affected by above
        ENCH_IDEALISED,
        ENCH_BOUND_SOUL,
        ENCH_INFESTATION,
        ENCH_STILL_WINDS,
        ENCH_RING_OF_THUNDER,

        ENCH_WHIRLWIND_PINNED,
        ENCH_VORTEX,
        ENCH_VORTEX_COOLDOWN,
        ENCH_VILE_CLUTCH_OLD,

        ENCH_FLOODED,
        ENCH_RING_OF_FLAMES,
        ENCH_RING_OF_CHAOS,
        ENCH_RING_OF_MUTATION,
        ENCH_RING_OF_FOG,
        ENCH_RING_OF_ICE,
        ENCH_RING_OF_MISERY,
        ENCH_RING_OF_ACID,
        ENCH_RING_OF_MIASMA,
        ENCH_CONCENTRATE_VENOM,
        ENCH_FIRE_CHAMPION,
        ENCH_ANGUISH,

        ENCH_SIMULACRUM,
        ENCH_NECROTISE,

        ENCH_CONTAM,

        ENCH_PURSUING,

        ENCH_BOUND,
        ENCH_BULLSEYE_TARGET,
        ENCH_VITRIFIED,
        ENCH_INSTANT_CLEAVE,
        ENCH_PROTEAN_SHAPESHIFTING,
        ENCH_SIMULACRUM_SCULPTING,
        ENCH_CURSE_OF_AGONY,
        ENCH_CHANNEL_SEARING_RAY,
        ENCH_TOUCH_OF_BEOGH,
        ENCH_VENGEANCE_TARGET,
        ENCH_RIMEBLIGHT,
        ENCH_MAGNETISED,
        ENCH_ARMED,
        ENCH_MISDIRECTED,
        ENCH_CHANGED_APPEARANCE,  // Visual change for player shadow during Shadowslip
        ENCH_SHADOWLESS,
        ENCH_DOUBLED_VIGOUR,
        ENCH_KINETIC_GRAPNEL,
        ENCH_TEMPERED,
        ENCH_HATCHING,
        ENCH_BLINKITIS,
        ENCH_CHAOS_LACE,
        ENCH_VEXED,
        ENCH_DEEP_SLEEP,
        ENCH_DROWSY,
        ENCH_VAMPIRE_THRALL,
        ENCH_PYRRHIC_RECOLLECTION,
        ENCH_CLOCKWORK_BEE_CAST,
        ENCH_PHALANX_BARRIER,
        ENCH_FIGMENT,
        ENCH_PARADOX_TOUCHED,
        ENCH_WARDING,
        ENCH_DIMINISHED_SPELLS,
        ENCH_ORB_COOLDOWN,
        ENCH_SUNDER_CHARGE,
        // Update enchant_names[] in mon-ench.cc when adding or removing
        // enchantments.
        NUM_ENCHANTMENTS
    };

}
