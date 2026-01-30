#pragma once
#include <cstdint>

#include "art-enum.h"
#include "artefact-prop-type.h"
#include "artefact.h"
#include "bitary.h"
#include "equipment-slot.h"
#include "fixedvector.h"
#include "item-prop-enum.h"
#include "transformation.h"
#include "object-class-type.h"

// Represents a single instance of an item being equipped in a slot by a player.
struct PlayerEquipEntry
{
    // The index of the equipped item in the player's inventory.
    int8_t item;

    // The type of slot being occupied by this item.
    EEquipmentSlot slot;

    // True if this item is currently melded.
    bool melded;

    // True if this is an item that activates when worn with max HP/MP (ie:
    // regeneration items) and max HP/MP has been reached while wearing it.
    bool attuned;

    // True if this is an item which occupies multiple slots (ie: Lear's Hauberk)
    // and this is not its main slot. (So we can know which slots are occupied
    // without counting the item's bonuses multiple times.)
    bool is_overflow;

    ItemDef& get_item() const;

    PlayerEquipEntry(ItemDef& _item, EEquipmentSlot _slot, bool _is_overflow = false);
    PlayerEquipEntry(int _item, EEquipmentSlot _slot, bool _melded, bool _attuned,
                       bool _is_overflow);
};
struct PlayerEquipSet
{
    // The number of each type of equipment slot that the player currently has
    FixedVector<int, NUM_EQUIP_SLOTS> num_slots;

    // List of every equipped item and properties relevant to its equip state
    vector<PlayerEquipEntry> items;

    // Combined total of all artprops on all equipped and active artefacts
    // (including talisman)
    artefact_properties_t artprop_cache;

    // Cache of tally of all egos on active armour
    FixedVector<uint8_t, NUM_REAL_SPECIAL_ARMOURS> armour_egos;
    FixedVector<bool, NUM_GIZMOS> gizmo_egos;

    // Cache of which unrandarts are currently equipped, stored as a set of
    // bitflags corresponding to that unrand's ID. The corresponding bit will
    // be set in unrand_equipped whether the unrand is melded or not, but only
    // in unrand_active if it is currently unmelded.
    FixedBitVector<NUM_UNRANDARTS> unrand_equipped;
    FixedBitVector<NUM_UNRANDARTS> unrand_active;

    // Number of unrands that we should run the _*_world_reacts function for.
    int do_unrand_reacts;

    // Number of unrands that we should run the _*_death_effects function for.
    int do_unrand_death_effects;

    PlayerEquipSet();

    // Initialises proper values for cached values. (To be called after full
    // set of items is added.)
    void update();

    // Querying methods
    int wearing_ego(EObjectClassType obj_type, int ego) const;
    int wearing(EObjectClassType obj_type, int sub_type,
                bool count_plus, bool check_attunement) const;
    int get_artprop(artefact_prop_type prop) const;
    vector<ItemDef*> get_slot_items(EEquipmentSlot slot, bool include_melded = false,
                                     bool attuned_only = false) const;
    vector<PlayerEquipEntry> get_slot_entries(EEquipmentSlot slot) const;
    ItemDef* get_first_slot_item(EEquipmentSlot slot, bool include_melded = false) const;
    PlayerEquipEntry& get_entry_for(const ItemDef& item);

    bool innate_slot_is_covered(EEquipmentSlot slot) const;
    bool has_compatible_slot(EEquipmentSlot slot, bool include_form = false) const;

    // Basic mutators
    void add(ItemDef& item, EEquipmentSlot slot);
    void remove(const ItemDef& item);

    // Melding-related functions
    void meld_equipment(int slots, bool skip_effects = false);
    void meld_equipment(vector<ItemDef*> to_meld, bool skip_effects = false);
    void unmeld_slot(EEquipmentSlot slot, bool skip_effects = false);
    void unmeld_all_equipment(bool skip_effects = false);
    bool is_melded(const ItemDef& item);

    // Functions related to the equipping/unequipping process
    EEquipmentSlot find_compatible_occupied_slot(const ItemDef& old_item,
                                                 const ItemDef& new_item) const;
    EEquipmentSlot find_equipped_slot(const ItemDef& item) const;
    EEquipmentSlot find_slot_to_equip_item(const ItemDef& item,
                                           bool& requires_replace,
                                           bool ignore_curses = false) const;
    EEquipmentSlot find_free_compatible_slot(EEquipmentSlot base_slot) const;
    void find_removable_items_for_slot(EEquipmentSlot base_slot,
                                       vector<ItemDef*>& to_replace,
                                       bool ignore_curses = false,
                                       bool quiet = true) const;

    int needs_chain_removal(const ItemDef& item, vector<ItemDef*>& to_replace,
                            bool cursed_okay = false);

    vector<ItemDef*> get_forced_removal_list(bool force_full_check = false,
                                              bool is_save_cleanup = false);

    void shift_twohander_to_slot(EEquipmentSlot new_slot);

private:
    void handle_melding(vector<ItemDef*>& to_meld, bool skip_effects);
    void handle_unmelding(vector<ItemDef*>& to_unmeld, bool skip_effects);
};

int get_player_equip_slot_count(EEquipmentSlot slot, string* zero_reason = nullptr,
                                bool count_melded_unrands = false,
                                bool count_items = true);
FixedVector<int, NUM_EQUIP_SLOTS> get_total_player_equip_slots();
const vector<EEquipmentSlot>& get_alternate_slots(EEquipmentSlot slot);

bool can_equip_item(const ItemDef& item, bool include_form = false,
                    string* veto_reason = nullptr);

// XXX: the msg flag isn't implemented in all cases.
void equip_item(EEquipmentSlot slot, int item_slot, bool msg=true,
                bool skip_effects=false);
bool unequip_item(ItemDef& item, bool msg=true, bool skip_effects=false);

bool slot_is_melded(EEquipmentSlot slot);

void autoequip_item(ItemDef& item);

void equip_effect(int item_slot, bool unmeld, bool msg);
void unequip_effect(int item_slot, bool meld, bool msg);

struct ItemDef;
void equip_artefact_effect(ItemDef &item, bool *show_msgs, bool unmeld);
void unequip_artefact_effect(ItemDef &item, bool *show_msgs, bool meld);

bool acrobat_boost_active();
bool parrying_boost_active();

void unwield_distortion(bool brand = false);
