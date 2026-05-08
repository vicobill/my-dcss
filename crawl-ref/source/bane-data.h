/**
 * @file bane-data.h
 * @brief 灾祸数据定义
 * @details 定义灾祸结构体及其数据表，用于卢古努（Lugonu）的灾祸系统。
 *          每个灾祸条目记录类型、持续时间、名称和描述。
**/

#pragma once

#include "tag-version.h"

#include "bane-type.h"

/** @brief 灾祸定义
 *  @details 描述一种灾祸的属性，包括类型标识、持续时间和显示信息。
 */
struct bane_def
{
    bane_type   type;        /**< 灾祸类型 */
    short       duration;    /**< 灾祸持续时间（以 XP 为单位） */
    const char* name;        /**< 灾祸名称 */
    const char* description; /**< 在 'A' 技能界面上显示的描述文本 */
};

static const bane_def bane_data[] =
{
    {
        BANE_LETHARGY,
        BANE_DUR_LONG,
        "Lethargy",
        "You cover ground slowly.",
    },

    {
        BANE_HEATSTROKE,
        BANE_DUR_LONG,
        "Heatstroke",
        "You often become slowed when damaged by fire.",
    },

    {
        BANE_SNOW_BLINDNESS,
        BANE_DUR_LONG,
        "Snow-blindness",
        "You often become weak and blind when damaged by cold.",
    },

    {
        BANE_ELECTROSPASM,
        BANE_DUR_LONG,
        "Electrospasm",
        "You often become unable to move when damaged by electricity.",
    },

    {
        BANE_CLAUSTROPHOBIA,
        BANE_DUR_MEDIUM,
        "Claustrophobia",
        "Your slaying and spellpower are decreased in confined spaces.",
    },

    {
        BANE_STUMBLING,
        BANE_DUR_SHORT,
        "Stumbling",
        "Your evasion is greatly reduced on turns you move or wait in place.",
    },

#if TAG_MAJOR_VERSION == 34
    {
        BANE_RECKLESS_REMOVED,
        0,
        "the Removed",
        "You feel a strange sense of nostalgia.",
    },
#endif

    {
        BANE_SUCCOUR,
        BANE_DUR_MEDIUM,
        "Succour",
        "You heal other nearby enemies whenever you kill a monster.",
    },

    {
        BANE_MULTIPLICITY,
        BANE_DUR_MEDIUM,
        "Multiplicity",
        "Enemies in your sight sometimes split into clones of themselves.",
    },

    {
        BANE_DILETTANTE,
        BANE_DUR_MEDIUM,
        "the Dilettante",
        "You are less proficient with several skills.", // Overridden
    },

    {
        BANE_PARADOX,
        BANE_DUR_MEDIUM,
        "Paradox",
        "Enemies you spot sometimes become touched by paradox.",
    },

    {
        BANE_WARDING,
        BANE_DUR_MEDIUM,
        "Warding",
        "Enemies you encounter may be immune to damage from range.",
    },

    {
        BANE_HUNTED,
        BANE_DUR_LONG,
        "the Hunted",
        "When enemies are summoned, they will appear beside you instead.",
    },

    {
        BANE_MORTALITY,
        BANE_DUR_SHORT,
        "Mortality",
        "When alone and injured, reapers sometimes come to claim you.",
    },
};
