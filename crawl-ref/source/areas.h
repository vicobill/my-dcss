#pragma once

#include "tag-version.h"

enum class area_centre_type
{
    none,
    sanctuary,
    silence,
    halo,
    liquid,
    orb,
    umbra,
    quad,
    disjunction,
#if TAG_MAJOR_VERSION == 34
    hot,
#endif
};

void invalidate_agrid(bool recheck_new = false);

class Actor;
void areas_actor_moved(const Actor* act, const Vector2Int& oldpos);

void create_sanctuary(const Vector2Int& center, int time);
bool remove_sanctuary();
void decrease_sanctuary_radius();
bool sanctuary_exists();

int shrinking_aoe_range(int dur);

Vector2Int find_centre_for(const Vector2Int& f,
                          area_centre_type at = area_centre_type::none);

bool silenced(const Vector2Int& p);

// Does the given point lie within a halo?
bool haloed(const Vector2Int& p);

// or is the ground there liquefied?
// @param ledas_only If true, only return true if Leda's Liquefaction was
//                   responsible. This affects descriptions only.
bool liquefied(const Vector2Int& p, bool ledas_only = false);

// Is it enlightened by the orb?
bool orb_haloed(const Vector2Int& p);

// ...or by a quad damage?
bool quad_haloed(const Vector2Int& p);

// ...or by disjunction?
bool disjunction_haloed(const Vector2Int& p);

// ...or endarkened by an umbra?
bool umbraed(const Vector2Int& p);

#if TAG_MAJOR_VERSION == 34
// ...or is the area hot?
bool heated(const Vector2Int& p);
#endif
