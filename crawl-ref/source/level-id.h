/**
 * @file
 * @brief Level ID.
**/

#pragma once

#include "coord-def.h"
#include "tag-version.h"
#include "branch-type.h"

class reader;
class writer;

// Identifies a level. Should never include virtual methods or
// dynamically allocated memory (see code to push LevelId onto Lua
// stack in l-dgn.cc)
class LevelId
{
public:
    EBranchType branch;     // The branch in which the level is.
    int depth;              // What depth (in this branch - starting from 1)

public:
    // Returns the LevelId of the current level.
    static LevelId current();

    // Returns the LevelId of the level that the stair/portal/whatever at
    // 'pos' on the current level leads to.
    static LevelId get_next_level_id(const Vector2Int &pos);

    // Important that if run after this, ::is_valid() is false.
    LevelId()
        : branch(BRANCH_DUNGEON), depth(-1)
    {
    }
    LevelId(EBranchType br, int dep = 1)
        : branch(br), depth(dep)
    {
    }

    /// @throws bad_level_id if s could not be parsed.
    static LevelId parse_level_id(const string &s);
#if TAG_MAJOR_VERSION == 34
    static LevelId from_packed_place(const uint16_t place);
#endif

    string describe(bool long_name = false, bool with_number = true) const;

    void clear()
    {
        branch = BRANCH_DUNGEON;
        depth  = -1;
    }

    // Returns the absolute depth in the dungeon for the LevelId;
    // non-dungeon branches (specifically Abyss and Pan) will return
    // depths suitable for use in monster and item generation.
    int absdepth() const;

    bool is_valid() const
    {
        return branch < NUM_BRANCHES && depth > 0;
    }

    bool operator == (const LevelId &id) const
    {
        return branch == id.branch && depth == id.depth;
    }

    bool operator != (const LevelId &id) const
    {
        return !operator == (id);
    }

    bool operator <(const LevelId &id) const
    {
        return branch < id.branch || (branch==id.branch && depth < id.depth);
    }

    void save(writer&) const;
    void load(reader&);
};

// A position on a particular level.
struct level_pos
{
    LevelId      id;
    Vector2Int     pos;      // The grid coordinates on this level.

    level_pos() : id(), pos()
    {
        pos.x = pos.y = -1;
    }

    level_pos(const LevelId &lid, const Vector2Int &coord)
        : id(lid), pos(coord)
    {
    }

    level_pos(const LevelId &lid)
        : id(lid), pos()
    {
        pos.x = pos.y = -1;
    }

    // Returns the level_pos of where the player is standing.
    static level_pos current();

    bool operator == (const level_pos &lp) const
    {
        return id == lp.id && pos == lp.pos;
    }

    bool operator != (const level_pos &lp) const
    {
        return id != lp.id || pos != lp.pos;
    }

    bool operator <  (const level_pos &lp) const
    {
        return id < lp.id || (id == lp.id && pos < lp.pos);
    }

    bool is_valid() const
    {
        return id.depth > -1 && pos.x != -1 && pos.y != -1;
    }

    bool is_on(const LevelId _id)
    {
        return id == _id;
    }

    void clear()
    {
        id.clear();
        pos = Vector2Int(-1, -1);
    }

    void save(writer&) const;
    void load(reader&);
};
