#pragma once

#include "cleansing-flame-source-type.h"
#include "enchant-type.h"
#include "holy-word-source-type.h"
#include "random.h"
#include "spell-type.h"
#include "spl-cast.h"
#include "tag-version.h"
#include "torment-source-type.h"

class Actor;

ESpret cast_healing(int pow, bool fail);
bool heal_monster(Monster& patient, int amount);

/// List of monster enchantments which can be dispelled.
const EEnchantType dispellable_enchantments[] =
{
    ENCH_SLOW,
    ENCH_HASTE,
    ENCH_SWIFT,
    ENCH_MIGHT,
    ENCH_AGILE,
    ENCH_FEAR,
    ENCH_CONFUSION,
    ENCH_CORONA,
    ENCH_STICKY_FLAME,
    ENCH_CHARM,
    ENCH_PARALYSIS,
    ENCH_SICK,
    ENCH_PETRIFYING,
    ENCH_PETRIFIED,
    ENCH_REGENERATION,
    ENCH_STRONG_WILLED,
    ENCH_LOWERED_WL,
    ENCH_SILENCE,
    ENCH_TP,
    ENCH_LIQUEFYING,
    ENCH_INNER_FLAME,
    ENCH_INJURY_BOND,
    ENCH_FLAYED,
    ENCH_WEAK,
    ENCH_DIMENSION_ANCHOR,
    ENCH_TOXIC_RADIANCE,
    ENCH_FIRE_VULN,
    ENCH_POISON_VULN,
    ENCH_AGILE,
    ENCH_FROZEN,
    ENCH_SAP_MAGIC,
    ENCH_CORROSION,
    ENCH_DEFLECT_MISSILES,
    ENCH_RESISTANCE,
    ENCH_HEXED,
    ENCH_EMPOWERED_SPELLS,
    ENCH_BOUND_SOUL,
    ENCH_INFESTATION,
    ENCH_STILL_WINDS,
    ENCH_CONCENTRATE_VENOM,
    ENCH_MIRROR_DAMAGE,
    ENCH_BLIND,
    ENCH_FRENZIED,
    ENCH_ANTIMAGIC,
    ENCH_ANGUISH,
    ENCH_CONTAM,
    ENCH_BOUND,
    ENCH_ARMED,
    ENCH_VITRIFIED,
    ENCH_CURSE_OF_AGONY,
    ENCH_RIMEBLIGHT,
    ENCH_MAGNETISED,
    ENCH_BLINKITIS,
    ENCH_DIMINISHED_SPELLS,
    ENCH_VEXED,
};

bool player_is_debuffable();
bool player_is_cancellable();
string describe_player_cancellation(bool debuffs_only = false);
void debuff_player(bool ignore_resistance = false);
bool monster_is_debuffable(const Monster &mon);
bool monster_can_be_unravelled(const Monster &mon);
void debuff_monster(Monster &mon);

int detect_items(int pow);
int detect_creatures(int pow, bool telepathic = false);

ESpret cast_tomb(int pow, Actor* victim, int source, bool fail);

DiceDef beogh_smiting_dice(int pow, bool allow_random = true);
ESpret cast_smiting(int pow, Monster* mons, bool fail);

string unpacifiable_reason(const Monster& mon);
string unpacifiable_reason(const MonsterInfo& mi);

struct Bolt;

void holy_word(int pow, holy_word_source_type source, const Vector2Int& where,
               bool silent = false, Actor *attacker = nullptr);

void holy_word_monsters(Vector2Int where, int pow, holy_word_source_type source,
                        Actor *attacker = nullptr);
void holy_word_player(holy_word_source_type source);

void torment(Actor *attacker, torment_source_type taux, const Vector2Int& where);
int torment_actor(Actor* victim, Actor *attacker, torment_source_type taux);
int torment_player(const Actor *attacker, torment_source_type taux);

void setup_cleansing_flame_beam(Bolt &beam, int pow,
                                cleansing_flame_source caster,
                                Vector2Int where, Actor *attacker = nullptr);
void cleansing_flame(int pow, cleansing_flame_source caster, Vector2Int where,
                     Actor *attacker = nullptr);

ESpret cast_random_effects(int pow, Bolt& beam, bool fail);
void majin_bo_vampirism(Monster &mon, int damage);
void dreamshard_shatter();
