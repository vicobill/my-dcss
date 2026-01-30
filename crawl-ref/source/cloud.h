/**
 * @file
 * @brief Functions related to clouds.
**/

#pragma once

struct cloud_struct
{
    Vector2Int     pos;
    ECloudType    type;
    int           decay;
    uint8_t       spread_rate;
    EKillCategory whose;
    EKillerType   killer;
    mid_t         source;
    int           excl_rad;

    cloud_struct() : pos(), type(CLOUD_NONE), decay(0), spread_rate(0),
                     whose(KC_OTHER), killer(KILL_NONE), source(MID_NOBODY),
                     excl_rad(-1)
    {
    }
    cloud_struct(Vector2Int p, ECloudType c, int d, int spread, EKillCategory kc,
                 EKillerType kt, mid_t src, int excl);

    bool defined() const { return type != CLOUD_NONE; }
    bool temporary() const { return excl_rad == -1; }
    int exclusion_radius() const { return excl_rad; }

    Actor *agent() const;
    void set_whose(EKillCategory _whose);
    void set_killer(EKillerType _killer);

    string cloud_name(bool terse = false) const;
    void announce_actor_engulfed(const Actor *engulfee,
                                 bool beneficial = false) const;

    static EKillCategory killer_to_whose(EKillerType killer);
    static EKillerType   whose_to_killer(EKillCategory whose);
};

enum cloud_tile_variation
{
    CTVARY_NONE,     ///< fixed tile
    CTVARY_DUR,      ///< tile based on remaining cloud duration
    CTVARY_RANDOM,   ///< choose a random tile in set with every redraw
    CTVARY_MUTAGENIC,///< choose a tile for a mutagenic cloud
    CTVARY_VORTEX,   ///< choose a tile for a polar vortex cloud
};

struct cloud_tile_info
{
    tileidx_t base;                  ///< The base tile for the cloud type.
    cloud_tile_variation variation;  ///< How (and if) the tile should vary.
};

#define MEPH_HD_CAP 21

#define BLASTMOTE_POWER_KEY "blastspark_power"
#define BLASTMOTE_IMMUNE_KEY "blastmote_immune"

cloud_struct* cloud_at(Vector2Int pos);

ECloudType cloud_type_at(const Vector2Int &pos);
bool cloud_is_yours_at(const Vector2Int &pos);

void delete_all_clouds();
void delete_cloud(Vector2Int p);
void remove_vortex_clouds(mid_t whose);
void move_cloud(Vector2Int src, Vector2Int newpos);
void swap_clouds(Vector2Int p1, Vector2Int p2);

Vector2Int random_walk(Vector2Int start, int dist);

bool cloud_is_stronger(ECloudType ct, const cloud_struct& cloud);
bool place_cloud(ECloudType cl_type, const Vector2Int& ctarget,
                 int cl_range, const Actor *agent,
                 int spread_rate = -1, int excl_rad = -1,
                 bool do_conducts = true);

void manage_clouds();
void run_cloud_spreaders(int dur);
string desc_cloud_damage(ECloudType cl_type, bool vs_player);
void actor_apply_cloud(Actor *act);
bool actor_cloud_immune(const Actor &act, const cloud_struct &cloud);
bool actor_cloud_immune(const Actor &act, ECloudType type);
bool mons_avoids_cloud(const Monster* mons, Vector2Int pos,
                       bool placement = false);

colour_t get_cloud_colour(const cloud_struct &cloud);
Vector2Int get_cloud_originator(const Vector2Int& pos);

bool is_damaging_cloud(ECloudType type, bool temp = false, bool yours = false);
bool cloud_damages_over_time(ECloudType type, bool temp = false, bool yours = false);
bool is_harmless_cloud(ECloudType type);
bool is_opaque_cloud(ECloudType ctype);
string cloud_type_name(ECloudType type, bool terse = true);
ECloudType random_smoke_type();
ECloudType cloud_name_to_type(const string &name);
const cloud_tile_info& cloud_type_tile_info(ECloudType type);
bool cloud_is_removed(ECloudType type);

void start_still_winds();
void end_still_winds();
void surround_actor_with_cloud(const Actor* a, ECloudType cloud);

bool chaos_affects_actor(Actor* victim, Actor* source);

bool get_vortex_phase(const Vector2Int& loc);
