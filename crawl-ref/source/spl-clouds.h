#pragma once

#include "cloud-type.h"
#include "spl-cast.h"

struct Bolt;
class dist;
class Actor;

ESpret cast_putrefaction(Monster* target, int pow, bool fail);

ESpret kindle_blastmotes(int pow, bool fail);
void explode_blastmotes_at(Vector2Int p);

void big_cloud(ECloudType cl_type, const Actor *agent, const Vector2Int& where,
               int pow, int size, int spread_rate = -1);

ESpret cast_freezing_cloud(int pow, Bolt &beam, bool fail);

void holy_flames(Monster* caster, Actor* defender);

ESpret scroll_of_poison(bool unknown);
