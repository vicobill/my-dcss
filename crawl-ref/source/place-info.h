#pragma once

class PlaceInfo
{
public:
    branch_type branch;

    uint32_t num_visits;
    uint32_t levels_seen;

    uint32_t mon_kill_exp;
    uint32_t mon_kill_num[KC_NCATEGORIES];

    int turns_total;
    int turns_explore;
    int turns_travel;
    int turns_interlevel;
    int turns_resting;
    int turns_other;

    int elapsed_total;
    int elapsed_explore;
    int elapsed_travel;
    int elapsed_interlevel;
    int elapsed_resting;
    int elapsed_other;

public:
    PlaceInfo();

    bool is_global() const;

    void assert_validity() const;

    const string short_name() const;

    const PlaceInfo &operator += (const PlaceInfo &other);
    const PlaceInfo &operator -= (const PlaceInfo &other);
    PlaceInfo operator + (const PlaceInfo &other) const;
    PlaceInfo operator - (const PlaceInfo &other) const;
};

class LevelXPInfo
{
public:
    level_id level;

    uint32_t non_vault_xp;
    uint32_t non_vault_count;
    uint32_t vault_xp;
    uint32_t vault_count;

public:
    LevelXPInfo();
    LevelXPInfo(const level_id &level);

    bool is_global() const;

    void assert_validity() const;

    const LevelXPInfo &operator += (const LevelXPInfo &other);
    const LevelXPInfo &operator -= (const LevelXPInfo &other);
    LevelXPInfo operator + (const LevelXPInfo &other) const;
    LevelXPInfo operator - (const LevelXPInfo &other) const;
};
