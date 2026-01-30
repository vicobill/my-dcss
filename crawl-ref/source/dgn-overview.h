/**
 * @file
 * @brief "Overview" functionality
**/

#pragma once

#include <vector>

#include "stash.h"

void overview_clear();

void seen_notable_thing(EDungeonFeatureType which_thing, const Vector2Int& pos);
bool move_notable_thing(const Vector2Int& orig, const Vector2Int& dest);
bool overview_knows_portal(EBranchType portal);
int  overview_knows_num_portals(EDungeonFeatureType portal);
void display_overview();
void unnotice_feature(const level_pos &pos);
string overview_description_string(bool display);
void enter_branch(EBranchType branch, LevelId from);
void mark_corrupted_level(LevelId li);
void seen_tracked_feature(EDungeonFeatureType feat);
void explored_tracked_feature(EDungeonFeatureType feat);

///////////////////////////////////////////////////////////
void set_level_exclusion_annotation(string str,
                                    LevelId li = LevelId::current());
void clear_level_exclusion_annotation(LevelId li = LevelId::current());
void set_unique_annotation(Monster* mons,
                           const LevelId level = LevelId::current());
void remove_unique_annotation(Monster* mons);

string get_level_annotation(LevelId li = LevelId::current(),
                            bool skip_excl = false, bool skip_uniq = false,
                            bool use_colour = false, int colour = LIGHTRED);

bool level_annotation_has(string str, LevelId li = LevelId::current());

void annotate_level(LevelId li);
void do_annotate();
void clear_level_annotations(LevelId li);

class writer;
class reader;
void marshallUniqueAnnotations(writer& outf);
void unmarshallUniqueAnnotations(reader& inf);
bool connected_branch_can_exist(EBranchType br);
