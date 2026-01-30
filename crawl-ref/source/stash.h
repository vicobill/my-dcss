/**
 * @file
 * @brief Classes tracking player stashes
**/

#pragma once

#include <map>
#include <string>
#include <vector>

#include "shopping.h"
#include "trap-type.h"

class input_history;
class reader;
class writer;

struct stash_search_result;
class Stash
{
public:
    Stash(Vector2Int pos_ = Vector2Int());
    Stash(const Stash &) = default;
    Stash& operator=(const Stash &) = default;

    static bool is_boring_feature(EDungeonFeatureType feat);

    static string stash_item_name(const ItemDef &item);
    void update();
    void save(writer&) const;
    void load(reader&);

    string description() const;
    string feature_description() const;
    vector<ItemDef> get_items() const;

    // Returns true if this Stash contains items that are eligible for
    // autopickup.
    bool pickup_eligible() const;

    // Returns true if this Stash contain items not handled by autopickup and
    // auto_sacrifce
    bool needs_stop() const;

    // Returns true if this Stash is unvisited since the last update.
    bool unvisited() const;

    vector<stash_search_result> matches_search(
        const string &prefix, const base_pattern &search) const;

    void write(FILE *f, Vector2Int refpos, string place = "",
               bool identify = false) const;

    bool empty() const
    {
        return items.empty() && feat == DNGN_FLOOR;
    }

    bool is_visited() const {  return visited; }

private:
    void _update_corpses(int rot_time);
    void _update_identification();
    void add_item(ItemDef &item, bool add_to_front = false);

private:
    bool visited;      // Is this correct to the best of our knowledge?
    Vector2Int pos;
    EDungeonFeatureType feat;
    string feat_desc; // Only for interesting features.
    trap_type trap;

    vector<ItemDef> items;

    static bool are_items_same(const ItemDef &, const ItemDef &,
                               bool exact = false);

    friend class LevelStashes;
    friend class ST_ItemIterator;
};

class ShopInfo
{
public:
    ShopInfo(const shop_struct& shop_ = shop_struct());

    vector<stash_search_result> matches_search(
        const string &prefix, const base_pattern &search) const;

    void save(writer&) const;
    void load(reader&);

    void write(FILE *f, bool identify = false) const;
    void show_menu(const level_pos& place) const;

    bool is_at(Vector2Int other) const { return shop.pos == other; }
    bool is_visited() const { return !shop.stock.empty(); }

    shop_struct shop;

private:
    string shop_item_name(const ItemDef &it) const;
    string shop_item_desc(const ItemDef &it) const;

    friend class ST_ItemIterator;
};

enum stash_match_type
{
    MATCH_UNKNOWN,
    MATCH_ITEM,
    MATCH_SHOP,
    MATCH_FEATURE,
    MATCH_NUM_MATCH_TYPE
};

struct stash_search_result
{
    // Where's this thingummy of interest.
    level_pos pos;

    // Number of levels the player must cross to reach the level the stash/shop
    // is on.
    int player_distance;

    // Type of thing found.
    stash_match_type match_type;

    // Text that describes this search result - usually the name of
    // the first matching item in the stash or the name of the shop.
    string match;

    // A string to use for a primary sort, if different from just `match`.
    string primary_sort;

    // Item that was matched.
    ItemDef item;

    // The shop in question, if this result is for a shop name.
    const ShopInfo *shop;

    // Type of feature, if this result is for a feature.
    EDungeonFeatureType feat;

    // Type of trap, if this result is for a trap.
    trap_type trap;

    // Whether the found items are in the player's inventory.
    bool in_inventory;

    // Are there duplicates? This is updated only after the initial search.
    int duplicates;
    int duplicate_piles;

    stash_search_result() : pos(), player_distance(0), match_type(), match(),
                            primary_sort(), item(), shop(nullptr), feat(),
                            trap(TRAP_UNASSIGNED), in_inventory(false),
                            duplicates(0), duplicate_piles(0)
    {
    }

    bool operator < (const stash_search_result &ssr) const
    {
        return player_distance < ssr.player_distance;
    }
};

class LevelStashes
{
public:
    LevelStashes();

    const Stash *find_stash(Vector2Int c) const;
    Stash *find_stash(Vector2Int c);
    const ShopInfo *find_shop(const Vector2Int& c) const;
    ShopInfo &get_shop(const Vector2Int& c);

    LevelId where() const;

    void get_matching_stashes(const base_pattern &search,
                              vector<stash_search_result> &results) const;

    // Update stash at (x,y).
    bool  update_stash(const Vector2Int& c);

    // Returns true if the square at c contains potentially interesting
    // swag that merits a personal visit (for EXPLORE_GREEDY).
    bool  needs_visit(const Vector2Int& c, bool autopickup) const;
    bool  shop_needs_visit(const Vector2Int& c) const;

    // Returns true if the items at c are not fully known to the stash-tracker
    // and the items are not all handled by autopickup.
    bool  needs_stop(const Vector2Int &c) const;

    void  add_stash(Vector2Int p);

    void  kill_stash(const Stash &s);
    void  move_stash(const Vector2Int& from, const Vector2Int& to);

    void  save(writer&) const;
    void  load(reader&);

    void  write(FILE *f, bool identify = false) const;
    string level_name() const;
    string short_level_name() const;

    bool  has_stashes() const { return m_stashes.size() + m_shops.size() > 0; }

    bool  is_current() const;

    void  remove_shop(const Vector2Int& c);
private:
    void _update_corpses(int rot_time);
    void _update_identification();
    void _waypoint_search(int n, vector<stash_search_result> &results) const;

    typedef map<Vector2Int, Stash> stashes_t;
    typedef vector<ShopInfo> shops_t;

    // which level
    LevelId m_place;
    stashes_t m_stashes;
    shops_t m_shops;

    friend class StashTracker;
    friend class ST_ItemIterator;
};

class StashTracker
{
public:
    StashTracker() : levels(), last_corpse_update(0)
    {
    }

    void search_stashes(string search_term = "");

    LevelStashes &get_current_level();
    LevelStashes *find_current_level();
    LevelStashes *find_level(const LevelId &pos);

    ShopInfo &get_shop(const Vector2Int& c)
    {
        return get_current_level().get_shop(c);
    }

    void remove_level(const LevelId &which = LevelId::current());

    void update_corpses();
    void update_identification();

    void update_visible_stashes();

    // Update stash at (x,y) on current level, returning true if a stash was
    // updated.
    bool update_stash(const Vector2Int& c);
    void move_stash(const Vector2Int& from, const Vector2Int& to);

    void add_stash(Vector2Int p);

    void save(writer&) const;
    void load(reader&);

    void write(FILE *f, bool identify = false) const;

    void dump(const char *filename, bool identify = false) const;

    void remove_shop(const level_pos &pos);
private:
    void get_matching_stashes(const base_pattern &search,
                              vector<stash_search_result> &results,
                              bool curr_lev = false) const;
    bool display_search_results(vector<stash_search_result> &results,
                                bool& sort_by_dist,
                                bool& filter_useless,
                                bool& default_execute,
                                base_pattern* search,
                                bool nohl,
                                size_t num_alt_matches);
    string stash_search_prompt();

private:
    typedef map<LevelId, LevelStashes> stash_levels_t;
    stash_levels_t levels;

    int last_corpse_update;

    friend class ST_ItemIterator;
};

class ST_ItemIterator
{
public:
    ST_ItemIterator();

    const ST_ItemIterator& operator ++ ();
    ST_ItemIterator operator ++ (int);

    operator bool() const;
    const ItemDef& operator *() const;
    const ItemDef* operator->() const;

    const LevelId  &place();
    const ShopInfo*  shop();
    unsigned         price();

private:
    LevelId        m_place;
    const ItemDef* m_item;
    unsigned        m_price;
    const ShopInfo* m_shop;

    StashTracker::stash_levels_t::const_iterator m_stash_level_it;
    LevelStashes::stashes_t::const_iterator      m_stash_it;
    LevelStashes::shops_t::const_iterator        m_shop_it;
    vector<ItemDef>::const_iterator             m_stash_item_it;
    vector<ItemDef>::const_iterator             m_shop_item_it;

private:
    void new_level();
};

extern StashTracker StashTrack;

void maybe_update_stashes();
bool is_stash(const Vector2Int& c);
string get_stash_desc(const Vector2Int& c);
void describe_stash(const Vector2Int& c);

vector<ItemDef> item_list_in_stash(const Vector2Int& pos);

string userdef_annotate_item(const char *s, const ItemDef *item);
string stash_annotate_item(const char *s, const ItemDef *item);

#define STASH_LUA_SEARCH_ANNOTATE "ch_stash_search_annotate_item"
#define STASH_LUA_DUMP_ANNOTATE   "ch_stash_dump_annotate_item"
