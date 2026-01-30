/**
 * @file
 * @brief Misc functions.
**/

#pragma once

#include "coord.h"

#include <algorithm>
#include <chrono>
#include <vector>

using std::vector;

void transpose_with_monster(Monster *mon_to_swap);

void handle_real_time(chrono::time_point<chrono::system_clock> when
                      = chrono::system_clock::now());

bool december_holidays();
bool today_is_halloween();
bool today_is_serious();
bool now_is_morning();

unsigned int breakpoint_rank(int val, const int breakpoints[],
                             unsigned int num_breakpoints);

struct counted_monster_list
{
    counted_monster_list() { };
    counted_monster_list(vector<Monster *> ms);
    typedef pair<const Monster* ,int> counted_monster;
    typedef vector<counted_monster> counted_list;
    counted_list list;
    void add(const Monster* mons);
    int count() const;
    bool empty() const { return list.empty(); }
    string describe(description_level_type desc = DESC_THE) const;
};

struct attacked_monster_list
{
    void add(const Monster& mons, string adj, string suffix, bool penance);
    int count() const { return m_victims.count(); };
    bool empty() const { return m_victims.empty(); }
    string describe() const;
    bool penance() const { return m_penance; };
    const char* suffix() const { return m_suffix.c_str(); }

private:
    counted_monster_list m_victims;
    string m_adj;
    string m_suffix;
    bool m_penance = false;
};
