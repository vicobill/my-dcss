#pragma once

class Actor;
class Monster;

void blink_other_close(Actor* victim, const Vector2Int& target);
bool blink_player_away(Monster* caster);
bool blink_away(Monster* mon, bool self_cast = false);
bool blink_away(Monster* mon, Actor* caster, bool from_seen = true,
                bool self_cast = false, int max_dist = LOS_RADIUS);
void blink_range(Monster &mon);
void blink_close(Monster &mon);
void mons_relocated(Monster* mons);
bool monster_blink(Monster* mons, bool ignore_stasis = false, bool quiet = false);
bool monster_space_valid(const Monster* mons, Vector2Int target,
                         bool forbid_sanctuary);
void monster_teleport(Monster* mons, bool instan, bool silent = false,
                      bool away_from_player = false, const Actor* agent = nullptr);

vector<Vector2Int> find_blink_targets();
bool valid_blink_destination(const Actor &moved, const Vector2Int& target,
                             bool forbid_sanctuary = false,
                             bool forbid_unhabitable = true,
                             bool incl_unseen = true);
bool random_near_space(const Actor* victim,
                       const Vector2Int& origin, Vector2Int& target,
                       bool allow_adjacent = false,
                       int max_distance = LOS_RADIUS,
                       bool forbid_sanctuary = false,
                       bool forbid_unhabitable = true);
