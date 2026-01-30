#pragma once

#include <vector>

#include "externs.h"
#include "god-type.h"
#include "spl-cast.h"

using std::vector;

#define ANIMATE_DEAD_POWER_KEY "animate_dead_power"

#define SPIKE_LAUNCHER_TIMER "spike_launcher_timer"
#define SPIKE_LAUNCHER_POWER "spike_launcher_power"

class Actor;

ESpret cast_sublimation_of_blood(int pow, bool fail);
ESpret cast_death_channel(int pow, EGodType god, bool fail);
ESpret cast_animate_dead(int pow, bool fail);

vector<Vector2Int> find_sigil_locations(bool tracer);
ESpret cast_sigil_of_binding(int pow, bool fail, bool tracer);
void trigger_binding_sigil(Actor& actor);

enum class recall_t
{
    yred,
    beogh,
};

struct passwall_path
{
    passwall_path(const Actor &act, const Vector2Int& dir, const int max_range);
    Vector2Int start;
    Vector2Int delta;
    int range;
    bool dest_found;

    Vector2Int actual_dest;
    vector<Vector2Int> path;

    bool spell_succeeds() const;
    int max_walls() const;
    int actual_walls() const;
    bool is_valid(string *fail_msg) const;
    bool check_moveto() const;
    vector <Vector2Int> possible_dests() const;
};

void do_player_recall(recall_t type);
void recall_orders(Monster *mons);
bool try_recall(mid_t mid);
void do_player_recall(int time);
void end_recall();

bool passwall_simplified_check(const Actor &act);
ESpret cast_passwall(const Vector2Int& delta, int pow, bool fail);
ESpret cast_intoxicate(int pow, bool fail, bool tracer = false);

vector<Vector2Int> find_spike_launcher_walls();
ESpret cast_spike_launcher(int pow, bool fail);
void handle_spike_launcher(int delay);
void end_spike_launcher();
