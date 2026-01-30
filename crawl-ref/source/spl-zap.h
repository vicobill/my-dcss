#pragma once

#include "ability-type.h"
#include "spell-type.h"
#include "zap-type.h"

zap_type spell_to_zap(ESpellType spell);
zap_type ability_to_zap(EAbilityType abil);
ESpellType zap_to_spell(zap_type zap);
