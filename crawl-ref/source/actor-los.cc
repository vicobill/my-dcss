#include "AppHdr.h"

#include "actor.h"

#include "coord.h"
#include "god-passive.h"
#include "los-type.h"
#include "losglobal.h"
#include "state.h"

bool Actor::observable() const
{
    return crawl_state.game_is_arena() || is_player() || you.can_see(*this);
}

bool Actor::see_cell(const Vector2Int &p) const
{
    if (!in_bounds(pos()))
        return false; // actor is off the map

    return cell_see_cell(pos(), p, LOS_DEFAULT);
}

bool Player::see_cell(const Vector2Int &p) const
{
    if (!map_bounds(p))
        return false; // Players can't see (-1,-1) but maybe can see (0,0).
    if (crawl_state.game_is_arena() || crawl_state.arena_suspended)
        return true;
    if (!on_current_level)
        return false;
    if (!in_bounds(pos()))
        return false; // A non-arena player at (0,0) can't see anything.
    if (wizard_vision || you.duration[DUR_REVELATION])
        return (pos() - p).rdist() <= current_vision;
    return Actor::see_cell(p);
}

bool Actor::can_see(const Actor &target) const
{
    return target.visible_to(this) && see_cell(target.pos());
}

bool Actor::see_cell_no_trans(const Vector2Int &p) const
{
    return cell_see_cell(pos(), p, LOS_NO_TRANS);
}

bool Player::trans_wall_blocking(const Vector2Int &p) const
{
    return see_cell(p) && !see_cell_no_trans(p);
}

bool Player::can_see(const Actor& a) const
{
    if (crawl_state.game_is_arena() || crawl_state.arena_suspended)
        return see_cell(a.pos());
    else
        return Actor::can_see(a);
}
