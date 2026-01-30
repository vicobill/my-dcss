/**
 * @file
 * @brief Provide a way to iterator over all actors, subject to a few common restrictions.
**/

#pragma once

#include "los-type.h"

class actor_near_iterator
{
public:
    actor_near_iterator(Vector2Int c, los_type los = LOS_DEFAULT);
    actor_near_iterator(const Actor* a, los_type los = LOS_DEFAULT);

    operator bool() const;
    Actor* operator*() const;
    Actor* operator->() const;
    actor_near_iterator& operator++();
    actor_near_iterator operator++(int);

protected:
    const Vector2Int center;
    los_type _los;
    const Actor* viewer;
    int i;
    const int max;

    bool valid(const Actor* a) const;
    void advance();
};

class monster_near_iterator
{
public:
    monster_near_iterator(Vector2Int c, los_type los = LOS_DEFAULT);
    monster_near_iterator(const Actor* a, los_type los = LOS_DEFAULT);

    operator bool() const;
    Monster* operator*() const;
    Monster* operator->() const;
    monster_near_iterator& operator++();
    monster_near_iterator operator++(int);
    bool operator==(const monster_near_iterator &other);
    bool operator!=(const monster_near_iterator &other);
    monster_near_iterator begin();
    monster_near_iterator end();

protected:
    const Vector2Int center;
    los_type _los;
    const Actor* viewer;
    int i;
    const int max;
    int begin_point;

    bool valid(const Monster* a) const;
    void advance();
};

class monster_iterator
{
public:
    monster_iterator();

    operator bool() const;
    Monster* operator*() const;
    Monster* operator->() const;
    monster_iterator& operator++();
    monster_iterator operator++(int);

protected:
    int i;
    const int max;
    void advance();
};

// Actor sorters for combination with the above
// Compare two actors, sorting farthest to nearest from {pos}
struct far_to_near_sorter
{
    Vector2Int pos;
    bool operator()(const Actor* a, const Actor* b);
};

// Compare two actors, sorting nearest to farthest from {pos}
struct near_to_far_sorter
{
    Vector2Int pos;
    bool operator()(const Actor* a, const Actor* b);
};
