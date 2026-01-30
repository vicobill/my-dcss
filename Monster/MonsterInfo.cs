using System.Collections.Generic;
using System.Numerics;
using System.Runtime.InteropServices;
using Unity.Collections;
using UnityEngine;
using static Unity.Collections.AllocatorManager;

namespace Hmls.Gameplay
{
    public  enum EMonsterInfoFlags
    {
        MB_STABBABLE,
        MB_MAYBE_STABBABLE,
        MB_BERSERK,
        MB_DORMANT,
        MB_SLEEPING,
        MB_UNAWARE,
        MB_WANDERING,
        MB_HASTED,
        MB_STRONG,
        MB_SLOWED,
        MB_FLEEING,
        MB_CONFUSED,
        MB_INVISIBLE,
        MB_POISONED,
        MB_MORE_POISONED,
        MB_MAX_POISONED,
        MB_ROTTING,
        MB_SUMMONED,
        MB_HALOED,
        MB_GLOWING,
        MB_CHARMED,
        MB_BURNING,
        MB_PARALYSED,
        MB_SICK,
        MB_CAUGHT,
        MB_WEBBED,
        MB_OLD_FRENZIED,
        MB_PETRIFYING,
        MB_PETRIFIED,
        MB_LOWERED_WL,
        MB_POSSESSABLE,
        MB_OLD_ENSLAVED,
        MB_SWIFT,
        MB_FRENZIED,
        MB_SILENCING,
        MB_MESMERIZING,
        MB_EVIL_ATTACK,
        MB_SHAPESHIFTER,
        MB_CHAOTIC,
        MB_SUBMERGED,
        MB_BLEEDING,
        MB_PREP_RESURRECT,
        MB_REGENERATION,
        MB_STRONG_WILLED,
        MB_MIRROR_DAMAGE,
        MB_SAFE,
        MB_UNSAFE,
        MB_NAME_SUFFIX, // [art] rat foo does...
        MB_NAME_ADJECTIVE, // [art] foo rat does...
        MB_NAME_REPLACE, // [art] foo does
        MB_NAME_UNQUALIFIED, // Foo does...
        MB_NAME_THE, // The foo does....
        MB_FADING_AWAY,
        MB_MOSTLY_FADED,
        MB_FEAR_INSPIRING,
        MB_WITHDRAWN,
        MB_ATTACHED,
        MB_DAZED,
        MB_MUTE,
        MB_BLIND,
        MB_DUMB,
        MB_MAD,
        MB_CLINGING,
        MB_NAME_ZOMBIE,
        MB_PERM_SUMMON,
        MB_INNER_FLAME,
        MB_UMBRAED,
        MB_OLD_ROUSED,
        MB_BREATH_WEAPON,
        MB_DEATHS_DOOR,
        MB_FIREWOOD,
        MB_TWO_WEAPONS,
        MB_NO_REGEN,
        MB_SUPPRESSED,
        MB_ROLLING,
        MB_RANGED_ATTACK,
        MB_NO_NAME_TAG,
        MB_MAGIC_ARMOUR,
        MB_WRETCHED,
        MB_SCREAMED,
        MB_WORD_OF_RECALL,
        MB_INJURY_BOND,
        MB_WATER_HOLD,
        MB_WATER_HOLD_DROWN,
        MB_FLAYED,
        MB_RETCHING,
        MB_WEAK,
        MB_DIMENSION_ANCHOR,
        MB_CONTROL_WINDS,
        MB_WIND_AIDED,
        MB_SUMMONED_NO_STAIRS, // Temp. summoned and capped monsters
        MB_SUMMONED_CAPPED,    // Expiring due to summons cap
        MB_TOXIC_RADIANCE,
        MB_GRASPING_ROOTS,
        MB_FIRE_VULN,
        MB_VORTEX,
        MB_VORTEX_COOLDOWN,
        MB_BARBS,
        MB_POISON_VULN,
        MB_AGILE,
        MB_FROZEN,
        MB_SIGN_OF_RUIN,
        MB_SAP_MAGIC,
        MB_SHROUD,
        MB_CORROSION,
        MB_SPECTRALISED,
        MB_SLOW_MOVEMENT,
        MB_LIGHTLY_DRAINED,
        MB_HEAVILY_DRAINED,
        MB_DEFLECT_MSL,
        MB_NEGATIVE_VULN,
        MB_CONDENSATION_SHIELD,
        MB_RESISTANCE,
        MB_HEXED,
        MB_BONE_ARMOUR,
        MB_CHANT_FIRE_STORM,
        MB_CHANT_WORD_OF_ENTROPY,
        MB_AIRBORNE,
        MB_BRILLIANCE_AURA,
        MB_EMPOWERED_SPELLS,
        MB_READY_TO_HOWL,
        MB_PARTIALLY_CHARGED,
        MB_FULLY_CHARGED,
        MB_GOZAG_INCITED,
        MB_PAIN_BOND,
        MB_IDEALISED,
        MB_BOUND_SOUL,
        MB_INFESTATION,
        MB_NO_REWARD,
        MB_STILL_WINDS,
        MB_SLOWLY_DYING,
        MB_PINNED,
        MB_VILE_CLUTCH,
        MB_FLOODED,
        MB_CLOUD_RING_THUNDER,
        MB_CLOUD_RING_FLAMES,
        MB_CLOUD_RING_CHAOS,
        MB_CLOUD_RING_MUTATION,
        MB_CLOUD_RING_FOG,
        MB_CLOUD_RING_ICE,
        MB_CLOUD_RING_MISERY,
        MB_CLOUD_RING_ACID,
        MB_CLOUD_RING_MIASMA,
        MB_WITHERING,
        MB_CRUMBLING,
        MB_ALLY_TARGET,
        MB_CANT_DRAIN,
        MB_CONCENTRATE_VENOM,
        MB_FIRE_CHAMPION,
        MB_SILENCE_IMMUNE,
        MB_ANTIMAGIC,
        MB_NO_ATTACKS,
        MB_RES_DROWN,
        MB_ANGUISH,
        MB_CLARITY,
        MB_DISTRACTED,
        MB_CANT_SEE_YOU,
        MB_UNBLINDABLE,
        MB_SIMULACRUM,
        MB_REFLECTING,
        MB_TELEPORTING,
        MB_CONTAM_LIGHT,
        MB_CONTAM_HEAVY,
        MB_PURSUING,
        MB_BOUND,
        MB_BULLSEYE_TARGET,
        MB_VITRIFIED,
        MB_CURSE_OF_AGONY,
        MB_RETREATING,
        MB_TOUCH_OF_BEOGH,
        MB_AWAITING_RECRUITMENT,
        MB_VENGEANCE_TARGET,
        MB_MAGNETISED,
        MB_RIMEBLIGHT,
        MB_ARMED,
        MB_SHADOWLESS,
        MB_PLAYER_SERVITOR,
        MB_FROZEN_IN_TERROR,
        MB_SOUL_SPLINTERED,
        MB_ENGULFING_PLAYER,
        MB_DOUBLED_VIGOUR,
        MB_ABJURABLE,
        MB_UNREWARDING,
        MB_MINION,
        MB_KINETIC_GRAPNEL,
        MB_TEMPERED,
        MB_HATCHING,
        MB_BLINKITIS,
        MB_NO_TELE,
        MB_CHAOS_LACE,
        MB_VEXED,
        MB_VAMPIRE_THRALL,
        MB_PYRRHIC_RECOLLECTION,
        MB_CLOCKWORK_BEE_CAST,
        MB_FIGMENT,
        MB_PARADOX,
        MB_WARDING,
        MB_PLAYER_DAMAGE_IMMUNE,    // Currently immune to damage from the player for any reason
        MB_DIMINISHED_SPELLS,
        MB_TESSERACT_SPAWN,
        MB_SUNDERING_READY,
        MB_SEE_INVIS,
        NUM_MB_FLAGS
    }

     
        public class MonsterInfoBase
        {
            public Vector2Int pos;
            public NativeBitArray  mb = new NativeBitArray( (int)EMonsterInfoFlags.NUM_MB_FLAGS, AllocatorManager.Persistent);
            public string mname;
            public EMonsterType type;
            public EMonsterType base_type;

        [StructLayout(LayoutKind.Explicit)]
        public struct U
    {
            // These must all be the same size!
            [FieldOffset(0)]
            public uint number; ///< General purpose number variable
            [FieldOffset(0)]
            public int num_heads;   ///< # of hydra heads
            [FieldOffset(0)]
            public int slime_size;  ///< # of slimes in this one
            [FieldOffset(0)]
            public int is_active;   ///< Whether this ballisto is active or not
        };
        private U _u;
        public uint number { get => _u.number; set => _u.number = value; }
        public int num_heads { get => _u.num_heads; set => _u.num_heads = value; }
        public int slime_size { get => _u.slime_size; set => _u.slime_size = value; }
        public int is_active { get => _u.is_active; set => _u.is_active = value; }
        public int _colour;
        public int ghost_colour;
        public EMonAttitudeType attitude;
        public EMonThreatLevelType threat;
        public EMonDamLevelType dam;
        // TODO: maybe we should store the position instead
        public EDungeonFeatureType fire_blocker;
        public EMonHolyType holi;
        public EMonIntelType mintel;
        public int hd;
        public int ac;
        public int ev;
        public int base_ev;
        public int sh;
        public int wl;
        public int slay;
        public resists_t mresists;
        public EMonItemuseType mitemuse;
        public int mbase_speed;
        public MonEnergyUsage menergy;
        public CrawlHashTable props;
        public string constrictor_name;
        public List<string> constricting_name;
        public MonsterSpells spells;
        public MonAttackDef[] attack = new MonAttackDef[G.MAX_NUM_ATTACKS];
        public bool can_go_frenzy;
        public bool can_feel_fear;
        public bool sleepwalking;
        public bool backlit;
        public bool umbraed;
        public int last_seen_at_turn;
        public int threat_range;

        public uint/*mid_t*/  client_id;
        public uint /*mid_t*/ summoner_id;
    };
}


}
