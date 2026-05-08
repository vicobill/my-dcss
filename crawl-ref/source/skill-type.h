#pragma once

/**
 * @file skill-type.h
 * @brief 技能类型
 * @details 定义游戏中的所有技能枚举。新增技能时必须更新 skills.cc 中的 skills[] 数组和
 *          skill_display_order[] 数组。切勿重排此枚举或改变已有技能的编号，存档兼容性依赖此顺序。
 */

#include "tag-version.h"

/**
 * @brief 技能类型
 * @details 包含所有战斗技能、魔法学派和通用技能。注意：此枚举的顺序不可更改，新增技能只能追加到末尾。
 *          [dshaligram] 若添加新技能，请更新 skills.cc，具体为 skills[] 数组和
 *          skill_display_order[]。新技能必须放在列表末尾或未使用的技能编号中。
 *          切勿重排此枚举或移动已有技能到新编号，存档兼容性依赖此顺序。
 */
enum skill_type
{
    SK_FIGHTING,                   /**< 战斗技能 */
    SK_FIRST_SKILL = SK_FIGHTING,
    SK_SHORT_BLADES,               /**< 短刃武器 */
    SK_FIRST_WEAPON = SK_SHORT_BLADES,
    SK_LONG_BLADES,                /**< 长刃武器 */
    SK_AXES,                       /**< 斧类武器 */
    SK_MACES_FLAILS,               /**< 锤/链枷武器 */
    SK_POLEARMS,                   /**< 长杆武器 */
    SK_STAVES,                     /**< 棍棒武器 */
    SK_LAST_MELEE_WEAPON = SK_STAVES,
#if TAG_MAJOR_VERSION == 34
    SK_SLINGS,                     /**< 投石索 */
#endif
    SK_RANGED_WEAPONS,             /**< 远程武器 */
#if TAG_MAJOR_VERSION == 34
    SK_CROSSBOWS,                  /**< 弩 */
    SK_LAST_WEAPON = SK_CROSSBOWS,
#else
    SK_LAST_WEAPON = SK_RANGED_WEAPONS,
#endif
    SK_THROWING,                   /**< 投掷技能 */
    SK_ARMOUR,                     /**< 护甲技能 */
    SK_DODGING,                    /**< 闪避技能 */
    SK_STEALTH,                    /**< 潜行技能 */
#if TAG_MAJOR_VERSION == 34
    SK_STABBING,                   /**< 背刺技能 */
#endif
    SK_SHIELDS,                    /**< 盾牌技能 */
#if TAG_MAJOR_VERSION == 34
    SK_TRAPS,                      /**< 陷阱技能 */
#endif
    SK_UNARMED_COMBAT,             /**< 徒手格斗 */
    SK_LAST_MUNDANE = SK_UNARMED_COMBAT,
    SK_SPELLCASTING,               /**< 施法技能 */
    SK_CONJURATIONS,               /**< 咒术系 */
    SK_FIRST_MAGIC_SCHOOL = SK_CONJURATIONS,
    SK_HEXES,                      /**< 巫术系 */
#if TAG_MAJOR_VERSION == 34
    SK_CHARMS,                     /**< 附魔系 */
#endif
    SK_SUMMONINGS,                 /**< 召唤系 */
    SK_NECROMANCY,                 /**< 死灵系 */
    SK_TRANSLOCATIONS,             /**< 位移系 */
    SK_FORGECRAFT,                 /**< 锻造系 */
    SK_FIRE_MAGIC,                 /**< 火系魔法 */
    SK_ICE_MAGIC,                  /**< 冰系魔法 */
    SK_AIR_MAGIC,                  /**< 气系魔法 */
    SK_EARTH_MAGIC,                /**< 地系魔法 */
    SK_ALCHEMY,                    /**< 炼金术 */
    SK_LAST_MAGIC = SK_ALCHEMY,
    SK_INVOCATIONS,                /**< 祈祷技能 */
    SK_EVOCATIONS,                 /**< 激发技能 */
    SK_SHAPESHIFTING,              /**< 变形技能 */
    SK_LAST_SKILL = SK_SHAPESHIFTING,
    NUM_SKILLS,                    /**< 技能总数（必须保持最后一个常规成员） */

    SK_BLANK_LINE,                 /**< 技能输出：空行 */
    SK_COLUMN_BREAK,               /**< 技能输出：分栏 */
    SK_TITLE,                      /**< 技能输出：标题 */
    SK_NONE,                       /**< 无技能 */
    SK_WEAPON,                     /**< 角色生成中使用：武器技能 */
};
