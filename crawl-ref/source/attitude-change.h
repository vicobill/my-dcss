#pragma once

#include "god-type.h"

void mons_att_changed(Monster* mons);

void fedhas_neutralise(Monster* mons);
void beogh_follower_convert(Monster* mons, bool orc_hit = false);
void slime_convert(Monster* mons);
void dismiss_god_summons(EGodType god);
enum class conv_t
{
    sight,
    deathbed,
    deathbed_follower,
    vengeance,
    vengeance_follower,
    resurrection,
};
void beogh_convert_orc(Monster* orc, conv_t conv);
void gozag_set_bribe(Monster* traitor);
void gozag_check_bribe(Monster* traitor);
void gozag_break_bribe(Monster* victim);
void do_conversions(Monster* target);
