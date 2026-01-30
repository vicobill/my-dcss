#pragma once

#include "enchant-type.h"
#include "externs.h"
#include "kill-category.h"
#include "mon-aura.h"

#define INFINITE_DURATION  30000
#define MAX_ENCH_DEGREE_DEFAULT  4
#define MAX_ENCH_DEGREE_ABJURATION  6

#define SIMULACRUM_POWER_KEY "simulacrum power"
#define FROZEN_IN_FEAR_KEY "mon_frozen_in_fear"

class Actor;
class Monster;

void update_mons_cloud_ring(Monster* mons);

class MonEnchant
{
public:
    EEnchantType  ench;
    int           degree;   // Used for various internal information that
                            // differs in meaning based on EEnchantType
                            // (eg: poison intensity, number of Curse of Agony
                            // charges, summon source for ENCH_SUMMON....)
    int           duration, maxduration;
    EKillCategory who;      // Source's alignment.
    mid_t         source;   // Who set this enchantment?

    EnchAuraType  ench_is_aura; // Whether the source is a passive aura
                                  // that needs regular checking.

public:
    MonEnchant(EEnchantType e = ENCH_NONE,
                const Actor *whose = 0,
                int dur = 0, int deg = 0,
                EnchAuraType ench_is_aura = AURA_NO);

    EKillerType killer() const;
    int kill_agent() const;
    Actor* agent() const;

    operator string () const;
    const char *kill_category_desc(EKillCategory) const;
    void merge_killer(EKillCategory who, mid_t whos);
    void cap_degree();

    void set_duration(const Monster* mons, const MonEnchant *exist);

    bool operator < (const MonEnchant &other) const
    {
        return ench < other.ench;
    }

    bool operator == (const MonEnchant &other) const
    {
        // NOTE: This does *not* check who/degree.
        return ench == other.ench;
    }

    MonEnchant &operator += (const MonEnchant &other);
    MonEnchant operator + (const MonEnchant &other) const;

private:
    int modded_speed(const Monster* mons, int hdplus) const;
    int calc_duration(const Monster* mons, const MonEnchant *added) const;
};

EEnchantType name_to_ench(const char *name);
int summ_dur(int degree);
