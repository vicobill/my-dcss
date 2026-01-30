/**
 * @file
 * @brief Movement, open-close door commands, movement effects.
**/

#pragma once

void player_displace_monster(Monster* mons, const Vector2Int &loc);

void player_did_deliberate_movement();
void remove_ice_movement();
bool cancel_harmful_move(bool physically = true);
void apply_noxious_bog(const Vector2Int old_pos);
bool apply_cloud_trail(const Vector2Int old_pos);
bool cancel_confused_move(bool stationary);
void open_door_action(Vector2Int move = {0,0});
void close_door_action(Vector2Int move);
bool prompt_dangerous_portal(EDungeonFeatureType ftype);
bool prompt_descent_shortcut(EDungeonFeatureType ftype);
Monster *get_rampage_target(Vector2Int move);
void move_player_action(Vector2Int move);
