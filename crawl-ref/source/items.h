/**
 * @file
 * @brief Misc (mostly) inventory related functions.
**/

#pragma once

#include <vector>

#include "god-type.h"
#include "mon-inv-type.h"
#include "item-prop.h"
#include "tag-version.h"

using std::vector;

// Ways to get items, other than finding them on the ground or looting them
// from slain monsters.
enum item_source_type
{
    IT_SRC_NONE   = 0,

    // Empty space for the gods

    AQ_SCROLL     = 100,
#if TAG_MAJOR_VERSION == 34
    AQ_CARD_GENIE,
#endif
    IT_SRC_START,
    IT_SRC_SHOP,
    AQ_INVENTED,

    // Empty space for new non-wizmode acquisition methods

    AQ_WIZMODE    = 200,
};

enum autopickup_level_type
{
    AP_FORCE_OFF = -1,
    AP_FORCE_NONE = 0,
    AP_FORCE_ON = 1,
};

enum inventory_category
{
    INVENT_GEAR,
    INVENT_CONSUMABLE,
    INVENT_ANY
};

/// top-priority item override colour
#define FORCED_ITEM_COLOUR_KEY "forced_item_colour"

int get_max_subtype(EObjectClassType base_type);
bool item_type_has_unidentified(EObjectClassType base_type);

bool dec_inv_item_quantity(int obj, int amount);
bool dec_mitm_item_quantity(int obj, int amount, bool player_action=true);

void inc_inv_item_quantity(int obj, int amount);
void inc_mitm_item_quantity(int obj, int amount);

bool move_item_to_grid(int *const obj, const Vector2Int& p,
                        bool silent = false);
void move_item_stack_to_grid(const Vector2Int& from, const Vector2Int& to);
void note_inscribe_item(ItemDef &item);
bool move_item_to_inv(ItemDef& item, bool quiet = false);
bool move_item_to_inv(int obj, int quant_got, bool quiet = false);
ItemDef* auto_assign_item_slot(ItemDef& item, bool quiet = false);
void mark_items_non_pickup_at(const Vector2Int &pos);
void clear_item_pickup_flags(ItemDef &item);
bool is_stackable_item(const ItemDef &item);
bool items_similar(const ItemDef &item1, const ItemDef &item2);
bool items_stack(const ItemDef &item1, const ItemDef &item2);
void get_gold(const ItemDef& item, int quant, bool quiet);

ItemDef *find_floor_item(EObjectClassType cls, int sub_type = -1);
int item_on_floor(const ItemDef &item, const Vector2Int& where);

void init_item(int item);

void add_held_books_to_library();

void link_items();

void fix_item_coordinates();

int get_mitm_slot(int reserve = 50);

void unlink_item(int dest);
void destroy_item(ItemDef &item, bool never_created = false);
void destroy_item(int dest, bool never_created = false);
void lose_item_stack(const Vector2Int& where);

string item_message(vector<const ItemDef *> const &items);
void item_check();
void identify_item(ItemDef& item);
void request_autopickup(bool do_pickup = true);
void id_floor_items();

bool player_on_single_stack();
void pickup_menu(int item_link);
void pickup(bool partial_quantity = false);

bool item_is_branded(const ItemDef& item);
bool item_is_unusual(const ItemDef& item);
bool item_is_worth_listing(const ItemDef& item);
vector<ItemDef*> item_list_on_square(int obj);
vector<const ItemDef*> const_item_list_on_square(int obj);

int copy_item_to_grid(const ItemDef &item, const Vector2Int& p,
                      int quant_drop = -1,    // item.quantity by default
                      bool mark_dropped = false,
                      bool silent = false);
Vector2Int item_pos(const ItemDef &item);

bool move_top_item(const Vector2Int &src, const Vector2Int &dest);

// Get the top item in a given cell. If there are no items, return nullptr.
const ItemDef* top_item_at(const Vector2Int& where);

void drop();

bool room_in_inventory(const ItemDef& new_item);
int inv_count(inventory_category category = INVENT_ANY);
int runes_in_pack();
int gems_found();
int gems_lost();
int gems_held_intact();

inventory_category inventory_category_for(EObjectClassType type);
inventory_category inventory_category_for(const ItemDef& item);

bool pickup_single_item(int link, int qty);

bool drop_item(int item_dropped, int quant_drop);
void drop_last();

EMonInvType get_mon_equip_slot(const Monster* mon, const ItemDef &item);

void origin_reset(ItemDef &item);
void origin_set(const Vector2Int& where);
void origin_set_monster(ItemDef &item, const Monster* mons);
bool origin_known(const ItemDef &item);
bool origin_describable(const ItemDef &item);
string origin_desc(const ItemDef &item);
void origin_purchased(ItemDef &item);
void origin_acquired(ItemDef &item, int agent);
void milestone_check(const ItemDef &item);
void origin_set_startequip(ItemDef &item);
void origin_set_unknown(ItemDef &item);
EGodType origin_as_god_gift(const ItemDef& item);
bool origin_is_acquirement(const ItemDef& item,
                           item_source_type *type = nullptr);

bool item_needs_autopickup(const ItemDef &, bool ignore_force = false);
bool can_autopickup();

bool need_to_autopickup();
void autopickup(bool forced = false);

void set_item_autopickup(const ItemDef &item, autopickup_level_type ap);
int item_autopickup_level(const ItemDef &item);

int find_free_slot(const ItemDef &i);

bool need_to_autoinscribe();
void request_autoinscribe(bool do_inscribe = true);
void autoinscribe();

bool item_is_equipped(const ItemDef &item, bool quiver_too = false);
bool item_is_melded(const ItemDef& item);
EEquipmentSlot item_equip_slot(const ItemDef &item);

void item_was_lost(const ItemDef &item);
void item_was_destroyed(const ItemDef &item);

bool get_item_by_name(ItemDef *item, const char* specs,
                      EObjectClassType class_wanted,
                      bool create_for_real = false);

bool get_item_by_exact_name(ItemDef &item, const char* name);

void move_items(const Vector2Int r, const Vector2Int p);
EObjectClassType get_random_item_mimic_type();

bool maybe_identify_base_type(ItemDef &item);
int count_movable_items(int obj);

#define WEAPON_NAME_KEY "weapon_name"

string get_weapon_name(const ItemDef &item, bool full_name);
void name_weapon(ItemDef &item);
void maybe_name_weapon(ItemDef &item, bool silent = false);
void say_farewell_to_weapon(const ItemDef &item);

bool valid_item_index(int i);

bool jewellery_is_redundant(const ItemDef& item);

// stack_iterator guarantees validity so long as you don't manually
// mess with ItemDef.link: i.e., you can kill the item you're
// examining but you can't kill the item linked to it.
class stack_iterator : public iterator<forward_iterator_tag, ItemDef>
{
public:
    explicit stack_iterator(const Vector2Int& pos, bool accessible = false);
    explicit stack_iterator(int start_link);

    bool operator==(const stack_iterator& rhs) const;
    static stack_iterator end() { return stack_iterator(NON_ITEM); };

    operator bool() const;
    ItemDef& operator *() const;
    ItemDef* operator->() const;
    int index() const;

    const stack_iterator& operator ++ ();
    stack_iterator operator ++ (int);
private:
    int cur_link;
    int next_link;
};

class mon_inv_iterator : public iterator<forward_iterator_tag, ItemDef>
{
public:
    explicit mon_inv_iterator(Monster& _mon);

    EMonInvType slot() const
    {
        return type;
    }

    operator bool() const;
    ItemDef& operator *() const;
    ItemDef* operator->() const;

    mon_inv_iterator& operator ++ ();
    mon_inv_iterator operator ++ (int);
private:
    Monster& mon;
    EMonInvType type;
};

/** All non-removed item subtypes for the specified base type */
static inline vector<int> all_item_subtypes(EObjectClassType base)
{
    vector<int> subtypes;
    for (int i = 0; i < get_max_subtype(base); ++i)
    {
        if (!item_type_removed(base, i))
            subtypes.push_back(i);
    }
    return subtypes;
}
