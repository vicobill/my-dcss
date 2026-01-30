/**
 * @file
 * @brief Functions used when picking squares.
**/

#pragma once

#include <vector>

#include "command-type.h"
#include "enum.h"
#include "mon-info.h"
#include "targ-mode-type.h"
#include "targeting-type.h"
#include "trap-type.h"
#include "view.h"

using std::vector;

struct describe_info;

class range_view_annotator
{
public:
    range_view_annotator(Targeter *range);
    virtual ~range_view_annotator();
};

class monster_view_annotator
{
public:
    monster_view_annotator(vector<Monster *> *monsters);
    virtual ~monster_view_annotator();
};

// An object that modifies the behaviour of the direction prompt.
class targeting_behaviour
{
public:
    targeting_behaviour(bool just_looking = false);
    virtual ~targeting_behaviour();

    virtual command_type get_command(int key);

    // Should we force a redraw?
    virtual bool should_redraw() const { return false; }
    // Clear the bit set above.
    virtual void clear_redraw()  { return; }

    // Update the prompt shown at top.
    virtual void update_top_prompt(string*) {}

    virtual bool targeted() { return true; }

    virtual string get_error() { return ""; }

    // Add relevant descriptions to the target status.
    virtual vector<string> get_monster_desc(const MonsterInfo& mi);
private:
    string prompt;

public:
    bool just_looking;
    desc_filter get_desc_func; // Function to add relevant descriptions
    maybe_bool needs_path;
};

struct direction_chooser_args
{
    Targeter *hitfunc;
    targeting_type restricts;
    targ_mode_type mode;
    int range;
    bool just_looking;
    bool needs_path;
    bool prefer_farthest;
    bool try_multizap;
    bool unrestricted; // for wizmode
    bool allow_shift_dir;
    confirm_prompt_type self;
    const char *target_prefix;
    string top_prompt;
    targeting_behaviour *behaviour;
    bool show_floor_desc;
    bool show_boring_feats;
    desc_filter get_desc_func;
    Vector2Int default_place;

    direction_chooser_args() :
        hitfunc(nullptr),
        restricts(DIR_NONE),
        mode(TARG_ANY),
        range(-1),
        just_looking(false),
        needs_path(true),
        prefer_farthest(false),
        try_multizap(false),
        unrestricted(false),
        allow_shift_dir(true),
        self(confirm_prompt_type::prompt),
        target_prefix(nullptr),
        behaviour(nullptr),
        show_floor_desc(false),
        show_boring_feats(true),
        get_desc_func(nullptr),
        default_place(0, 0)
    { }

};

class direction_chooser;

class direction_chooser_renderer : public view_renderer
{
public:
    direction_chooser_renderer(direction_chooser &directn) : m_directn(directn) {}
    void render(crawl_view_buffer& vbuf);
private:
    direction_chooser &m_directn;
};

class UIDirectionChooserView;

class direction_chooser
{
    friend class direction_chooser_renderer;
    friend class UIDirectionChooserView;
public:
    direction_chooser(dist& moves, const direction_chooser_args& args);
    bool noninteractive();
    bool choose_direction();
    string target_description() const;

private:
    void update_validity();

    bool targets_objects() const;
    bool targets_enemies() const;

    // Return the location where targeting should start.
    Vector2Int find_default_target();
    Vector2Int find_default_monster_target();
    Vector2Int find_default_object_target();

    bool process_command(command_type command);

    void handle_mlist_cycle_command(command_type key_command);
    void handle_wizard_command(command_type key_command, bool* loop_done);
    void handle_movement_key(command_type key_command, bool* loop_done);

    bool in_range(const Vector2Int& p) const;

    // Jump to the player.
    void move_to_you();

    // Cycle to the next (dir == 1) or previous (dir == -1) valid target in
    // range. (This is usually a monster, but may be a cell near a monster if
    // that is the only way to hit them, ie: a fireball hitting something just
    // out of range.)
    void cycle_target(int dir);

    void cycle_feature(char feature_class);

    // Set the remembered target to be the current target.
    void update_previous_target() const;

    // Finalise the current choice of target. Return true if
    // successful, false if failed (e.g. out of range.)
    bool select(bool allow_out_of_range, bool endpoint);
    bool select_compass_direction(const Vector2Int& delta);

    // Mark item for pickup, initiate movement.
    bool pickup_item();

    // Return true if we need to abort targeting due to a signal.
    bool handle_signals();

    void reinitialize_move_flags();

    // Return or set the current target.
    const Vector2Int& target() const;
    void set_target(const Vector2Int& new_target);

    Actor* targeted_actor() const;
    Monster* targeted_monster() const;

    // Calculates all friends/foes/other relevant points of interest in sight
    // and determines our cycle points.
    void calculate_target_info();

    // Determine cycle points for reachable objects (for Apportation).
    void fill_object_cycle_points();

    // Determine cycle points for features of a given type, in visible viewport.
    void fill_feature_cycle_points(char feature_class);

    // Tries to find a more acceptable default spot to target a given monster
    // (for when targeting it correctly may harm the player or an ally)
    Vector2Int find_acceptable_aim(const Monster* focus);

    // Functions which print things to the user.
    // Each one is commented with a sample output.

    // Whatever the caller defines. Typically something like:
    // Casting: Venom Bolt.
    // Can be modified by the targeting_behaviour.
    void print_top_prompt() const;

    // Press: ? - help, Shift-Dir - straight line, t - megabat
    void print_key_hints() const;

    // Here: An orc wizard, wielding a glowing orcish dagger, and wearing
    // an orcish robe (miasma, silenced, almost dead)
    // OR:
    // Apport: A short sword.
    void print_target_description(bool &did_cloud) const;

    // Prints a targeting prompt, with a string describing the monster
    // at the choosen target location respecting visibility, if any.
    // If there is a monster, dungeon features and clouds are also described.
    void print_target_monster_description(bool &did_cloud) const;
    // Prints an aiming prompt, for the top level item
    // at the current target location.
    // Used for spells targeting items, like aportation.
    void print_target_object_description() const;

    // You see 2 +3 dwarven bolts here.
    // There is something else lying underneath.
    void print_items_description() const;

    // Lava.
    //
    // If boring_too is false, then don't print anything on boring
    // terrain (i.e. floor.)
    void print_floor_description(bool boring_too) const;

    // Top level description method used to describe what is located in a cell
    void describe_cell() const;

    // Move the target to where the mouse pointer is (on tiles.)
    // Returns whether the move was valid, i.e., whether the mouse
    // pointer is in bounds.
    bool tiles_update_target();

    // Display the prompt when beginning targeting.
    void show_initial_prompt();

    void toggle_beam();

    void finalize_moves();
    void do_redraws();

    void draw_beam(crawl_view_buffer &vbuf);
    void highlight_summoner(crawl_view_buffer &vbuf);
    Vector2Int find_summoner();

    // Whether the current target is you.
    bool looking_at_you() const;

    // Whether the current target is valid.
    bool move_is_ok() const;

    void full_describe();
    void describe_target();
    void show_help();

    // Parameters.
    dist& moves;                // Output.
    targeting_type restricts;   // What kind of target do we want?
    targ_mode_type mode;        // Hostiles or friendlies?
    int range;                  // Max range to consider
    bool just_looking;
    bool prefer_farthest;       // Prefer to target the farthest monster.
    bool try_multizap;          // Whether to go to extra effort to find
                                // potential multizap shots.
    bool allow_shift_dir;       // Allow aiming in cardinal directions.
    confirm_prompt_type self;   // What do when aiming at yourself
    const char *target_prefix;  // A string displayed before describing target
    string top_prompt;          // Shown at the top of the message window
    targeting_behaviour *behaviour; // Can be nullptr for default
    bool show_floor_desc;       // Describe the floor of the current target
    bool show_boring_feats;
    Targeter *hitfunc;         // Determine what would be hit.
    Vector2Int default_place;    // Start somewhere other than you.pos()?

    // Internal data.
    RayDef beam;               // The (possibly invalid) beam.
    bool show_beam;             // Does the user want the beam displayed?
    bool have_beam;             // Is the currently stored beam valid?

    int cycle_index;                // Current index into cycle_pos
    vector<Vector2Int> cycle_pos;    // All calculated coordinates that we should
                                    // cycle through via +/-

    char feature_cache_type;        // Type of feature positions cached in
                                    // feature_cycle_pos
    vector<Vector2Int> feature_cycle_pos;    // Calculated coordinates to cycle
                                            // through via last feature cycle
                                            // command issued

    bool harmful_to_player;         // Whether to avoid aiming this in a way
                                    // that touches the player's cell.

    // All visible monster targets that could theoretically be affected by what
    // we are aiming (whether they are actually in range or not)
    vector<Monster*> valid_targs;

    // For certain spells (like Magnavolt) a list of aimable spots that should
    // be prioritized about others when picking a default target.
    vector<Vector2Int> preferred_targs;

    // All friends in sight.
    vector<Monster*> valid_friends;

    // What we need to redraw.
    bool need_viewport_redraw;
    bool need_cursor_redraw;
    bool need_text_redraw;
    bool need_all_redraw;       // All of the above.

    // Default behaviour, saved across instances.
    static targeting_behaviour stock_behaviour;

    direction_chooser_renderer renderer;

    bool unrestricted;
public:
    bool force_cancel;
    // TODO: fix the weird behaviour that led to this hack
    bool needs_path;            // Determine a ray while we're at it?
};

// Monster equipment description level.
enum mons_equip_desc_level_type
{
    DESC_WEAPON,
    DESC_NOTEWORTHY,
    DESC_NOTEWORTHY_AND_WEAPON,
    DESC_FULL,
};

void direction(dist &moves, const direction_chooser_args& args);

string get_cell_mouseover_tag(const Vector2Int &gc);
bool full_describe_square(const Vector2Int &c, bool cleanup = true);

string get_square_desc(const Vector2Int &pos);
string cell_monster_description(const Vector2Int& pos, bool include_areas = false,
                                targeting_behaviour* behavior = nullptr);
string cell_items_description(const Vector2Int& pos);
string cell_floor_description(const Vector2Int& pos, bool boring_too);

vector<string> get_monster_status_descriptors(const MonsterInfo& mi);

void describe_floor();
void _walk_on_decor(EDungeonFeatureType new_grid);
string get_monster_equipment_desc(const MonsterInfo& mi,
                                  //bool full_desc = true,
                                  mons_equip_desc_level_type level = DESC_FULL,
                                  EDescriptionLevelType mondtype = DESC_A,
                                  bool print_attitude = false);

string feature_description_at(const Vector2Int& where, bool covering = false,
                              EDescriptionLevelType dtype = DESC_A);
string raw_feature_description(const Vector2Int& where);
string feature_description(EDungeonFeatureType grid,
                           trap_type trap = NUM_TRAPS,
                           const string & cover_desc = "",
                           EDescriptionLevelType dtype = DESC_A,
                           LevelId place = LevelId::current());

vector<EDungeonFeatureType> features_by_desc(const base_pattern &pattern);

void full_describe_view();
void do_look_around(const Vector2Int &whence = Vector2Int(0, 0));
bool get_look_position(Vector2Int *c);

#ifdef USE_TILE
bool targeting_mouse_select(const Vector2Int &gc);
bool targeting_mouse_move(const Vector2Int &gc);
#endif

extern const struct Vector2Int Compass[9];
