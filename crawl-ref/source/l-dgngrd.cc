/***
 * @module dgn
 */
#include "AppHdr.h"

#include "l-libs.h"

#include "cluautil.h"
#include "coord.h"
#include "directn.h"
#include "dungeon.h"
#include "libutil.h"
#include "state.h"
#include "stringutil.h"
#include "terrain.h"

static int dgn_feature_number(lua_State *ls)
{
    const string &name = luaL_checkstring(ls, 1);
    PLUARET(integer, dungeon_feature_by_name(name));
}

static int dgn_feature_name(lua_State *ls)
{
    const unsigned feat = luaL_safe_checkint(ls, 1);
    PLUARET(string,
            dungeon_feature_name(static_cast<EDungeonFeatureType>(feat)));
}

static EDungeonFeatureType _get_lua_feature(lua_State *ls, int idx,
                                             bool optional = false)
{
    EDungeonFeatureType feat = (EDungeonFeatureType)0;
    if (lua_isnumber(ls, idx))
        feat = (EDungeonFeatureType)luaL_safe_checkint(ls, idx);
    else if (lua_isstring(ls, idx))
        feat = dungeon_feature_by_name(luaL_checkstring(ls, idx));
    else if (!optional)
        luaL_argerror(ls, idx, "Feature must be a string or a feature index.");

    return feat;
}

EDungeonFeatureType check_lua_feature(lua_State *ls, int idx, bool optional)
{
    const EDungeonFeatureType f = _get_lua_feature(ls, idx, optional);
    if (!optional && !f)
        luaL_argerror(ls, idx, "Invalid dungeon feature");
    return f;
}

#define FEAT(f, pos) \
EDungeonFeatureType f = check_lua_feature(ls, pos)

static int dgn_feature_desc(lua_State *ls)
{
    const EDungeonFeatureType feat =
    static_cast<EDungeonFeatureType>(luaL_safe_checkint(ls, 1));
    const description_level_type dtype =
        lua_isnumber(ls, 2)?
        static_cast<description_level_type>(luaL_safe_checkint(ls, 2)) :
            description_type_by_name(lua_tostring(ls, 2));
    const bool need_stop = lua_isboolean(ls, 3)? lua_toboolean(ls, 3) : false;
    const string s = feature_description(feat, NUM_TRAPS, "", dtype)
        + (need_stop ? "." : "");
    lua_pushstring(ls, s.c_str());
    return 1;
}

static int dgn_feature_desc_at(lua_State *ls)
{
    const description_level_type dtype =
        lua_isnumber(ls, 3) ?
        static_cast<description_level_type>(luaL_safe_checkint(ls, 3)) :
            description_type_by_name(lua_tostring(ls, 3));
    const bool need_stop = lua_isboolean(ls, 4)? lua_toboolean(ls, 4) : false;
    const string s = feature_description_at(coord_def(luaL_safe_checkint(ls, 1),
                                                      luaL_safe_checkint(ls, 2)),
                                            false, dtype)
        + (need_stop ? "." : "");
    lua_pushstring(ls, s.c_str());
    return 1;
}

static int dgn_max_bounds(lua_State *ls)
{
    lua_pushinteger(ls, GXM);
    lua_pushinteger(ls, GYM);
    return 2;
}

static int dgn_builder_bounds(lua_State *ls)
{
    lua_pushinteger(ls, dgn_builder_x());
    lua_pushinteger(ls, dgn_builder_y());
    return 2;
}

static int dgn_in_bounds(lua_State *ls)
{
    int x = luaL_safe_checkint(ls, 1);
    int y = luaL_safe_checkint(ls, 2);

    lua_pushboolean(ls, in_bounds(x, y));
    return 1;
}

static int dgn_grid(lua_State *ls)
{
    GETCOORD(c, 1, 2, map_bounds);

    if (!lua_isnone(ls, 3))
    {
        const EDungeonFeatureType feat = _get_lua_feature(ls, 3);
        if (feat)
        {
            if (crawl_state.generating_level)
                env.grid(c) = feat;
            else
            {
                revert_terrain_change(c);
                dungeon_terrain_changed(c, feat);
            }
        }
    }
    PLUARET(integer, env.grid(c));
}

LUAFN(dgn_distance)
{
    COORDS(p1, 1, 2);
    COORDS(p2, 3, 4);
    lua_pushinteger(ls, distance2(p1, p2));
    return 1;
}

LUAFN(dgn_seen_destroy_feat)
{
    EDungeonFeatureType feat = _get_lua_feature(ls, 1);

    lua_pushboolean(ls, seen_destroy_feat(feat));
    return 1;
}

const struct luaL_Reg dgn_grid_dlib[] =
{
{ "feature_number", dgn_feature_number },
{ "feature_name", dgn_feature_name },
{ "feature_desc", dgn_feature_desc },
{ "feature_desc_at", dgn_feature_desc_at },
{ "seen_destroy_feat", dgn_seen_destroy_feat },

{ "grid", dgn_grid },
{ "max_bounds", dgn_max_bounds },
{ "builder_bounds", dgn_builder_bounds },
{ "in_bounds", dgn_in_bounds },
{ "distance", dgn_distance },

{ nullptr, nullptr }
};
