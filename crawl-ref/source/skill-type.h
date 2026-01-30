#pragma once

#include "tag-version.h"

// [dshaligram] If you add a new skill, update skills.cc, specifically
// the skills[] array and skill_display_order[]. New skills must go at the
// end of the list or in the unused skill numbers. NEVER rearrange this enum or
// move existing skills to new numbers; save file compatibility depends on this
// order.
enum ESkillType
{
    SK_FIGHTING,    /** 近战战斗 */
    SK_FIRST_SKILL = SK_FIGHTING,
    SK_SHORT_BLADES,    /** 短剑类武器 */
    SK_FIRST_WEAPON = SK_SHORT_BLADES,
    SK_LONG_BLADES,      /** 长剑类武器 */
    SK_AXES,        /** 斧类武器 */
    SK_MACES_FLAILS,    /** 钉锤与狼牙棒 */
    SK_POLEARMS,         /** 长柄武器 */
    SK_STAVES,      /** 法杖 */
    SK_LAST_MELEE_WEAPON = SK_STAVES,
#if TAG_MAJOR_VERSION == 34
    SK_SLINGS,          /** 弹弓 */
#endif
    SK_RANGED_WEAPONS,  /** 远程武器 */
#if TAG_MAJOR_VERSION == 34
    SK_CROSSBOWS,       /** 弩 */
    SK_LAST_WEAPON = SK_CROSSBOWS,  
#else
    SK_LAST_WEAPON = SK_RANGED_WEAPONS,
#endif
    SK_THROWING,        /** 投掷武器 */
    SK_ARMOUR,          /** 盔甲 */
    SK_DODGING,         /** 闪避 */
    SK_STEALTH,         /** 潜行 */
#if TAG_MAJOR_VERSION == 34
    SK_STABBING,        /** 刺击武器 */
#endif
    SK_SHIELDS,         /** 盾牌 */
#if TAG_MAJOR_VERSION == 34
    SK_TRAPS,           /** 陷阱 */
#endif
    SK_UNARMED_COMBAT,      /** 徒手格斗 */
    SK_LAST_MUNDANE = SK_UNARMED_COMBAT,
    SK_SPELLCASTING,        /** 法术施放 */
    SK_CONJURATIONS,        /** 魔法召唤 */
    SK_FIRST_MAGIC_SCHOOL = SK_CONJURATIONS, // not SK_FIRST_MAGIC as no Spc
    SK_HEXES,               /** 咒术法术 */
#if TAG_MAJOR_VERSION == 34
    SK_CHARMS,                    /** 魅惑法术 */
#endif
    SK_SUMMONINGS,          /** 召唤法术 */
    SK_NECROMANCY,          /** 死灵法术 */
    SK_TRANSLOCATIONS,      /** 传送法术 */
    SK_FORGECRAFT,          /** 锻造法术 */
    SK_FIRE_MAGIC,          /** 火焰法术 */
    SK_ICE_MAGIC,           /** 冰霜法术 */
    SK_AIR_MAGIC,           /** 浮空法术 */
    SK_EARTH_MAGIC,         /** 大地法术 */
    SK_ALCHEMY,         /** 炼金术 */
    SK_LAST_MAGIC = SK_ALCHEMY,
    SK_INVOCATIONS,        /** 祷言 */
    SK_EVOCATIONS,      /** 唤魔法术 */
    SK_SHAPESHIFTING,   /** 变形术 */
    SK_LAST_SKILL = SK_SHAPESHIFTING,
    NUM_SKILLS,                        // must remain last regular member

    SK_BLANK_LINE,                     // used for skill output
    SK_COLUMN_BREAK,                   // used for skill output
    SK_TITLE,                          // used for skill output
    SK_NONE,
    SK_WEAPON,                         // used in character generation
};
