/**
 * @file
 * @brief Monster related wizard functions.
**/

#pragma once

#ifdef WIZARD

void wizard_create_spec_monster_name();
void wizard_detect_creatures();
void wizard_dismiss_all_monsters(bool force_all = false);
void debug_list_monsters();
void debug_stethoscope(int mon);
void debug_miscast(int target);
void debug_ghosts();

class Monster;
struct Vector2Int;

void wizard_apply_monster_blessing(Monster* mon);
void wizard_give_monster_item(Monster* mon);
void wizard_move_player_or_monster(const Vector2Int& where);
void wizard_make_monster_summoned(Monster* mon);
void wizard_polymorph_monster(Monster* mon);
void debug_make_monster_shout(Monster* mon);

void debug_pathfind(int mid);

#endif
