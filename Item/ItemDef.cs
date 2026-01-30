using System;
using System.Runtime.InteropServices;
using Hmls.Gameplay;
using UnityEngine;

namespace Hmls.Gameplay
{
    public class ItemDef
    {
        public EObjectClassType base_type; ///< basic class (eg OBJ_WEAPON)
        public byte sub_type;       ///< type within that class (eg WPN_DAGGER)
        [StructLayout(LayoutKind.Explicit)]
        public struct Union1
        {
            // These must all be the same size!
            [FieldOffset(0)]
            public short plus;                 ///< + to hit/dam (weapons)
            [FieldOffset(0)]
            public EMonsterType mon_type;   ///< corpse/chunk monster type
            [FieldOffset(0)]
            public ESkillType skill;        ///< the skill provided by a manual
            [FieldOffset(0)]
            public short charges;              ///< # of charges held by a wand, etc
            [FieldOffset(0)]
            public short tithe_state;          ///< tithe state of a stack of gold
        }
        public Union1 union1;
        public short plus { get => union1.plus; set => union1.plus = value; }
        public EMonsterType mon_type { get => union1.mon_type; set => union1.mon_type = value; }
        public ESkillType skill { get => union1.skill; set => union1.skill = value; }
        public short charges { get => union1.charges; set => union1.charges = value; }
        public short tithe_state { get => union1.tithe_state; set => union1.tithe_state = value; }
        [StructLayout(LayoutKind.Explicit)]
        public struct Union2
        {
            // These must all be the same size!
            [FieldOffset(0)]
            public short plus2;        ///< legacy/generic name for this union
            [FieldOffset(0)]
            public short skill_points; ///< # of skill points a manual gives
            [FieldOffset(0)]
            public short stash_freshness; ///< where stash.cc stores corpse freshness
        }
        public Union2 union2;
        public short plus2 { get => union2.plus2; set => union2.plus2 = value; }
        public short skill_points { get => union2.skill_points; set => union2.skill_points = value; }
        public short stash_freshness { get => union2.stash_freshness; set => union2.stash_freshness = value; }

        [StructLayout(LayoutKind.Explicit)]
        public struct Union3
        {
            // These must all be the same size!

            ///<summary> legacy/generic name </summary>
            [field: FieldOffset(0)]
            public int special;
            ///<summary>unrandart index (for get_unrand_entry) </summary> 
            [field: FieldOffset(0)]
            public int unrand_idx;
            ///<summary> appearance of un-ID'd items, by subtype.
            /// jewellery, scroll, staff, wand, potions
            /// </summary>
            [field: FieldOffset(0)]
            public uint subtype_rnd;
            // see comment in item_colour()
            [field: FieldOffset(0)]
            public int brand;              ///< weapon and armour brands
            [field: FieldOffset(0)]
            public int freshness;          ///< remaining time until a corpse rots
        }
        public Union3 union3;

        public int special { get => union3.special; set => union3.special = value; }
        public int unrand_idx { get => union3.unrand_idx; set => union3.unrand_idx = value; }
        public uint subtype_rnd { get => union3.subtype_rnd; set => union3.subtype_rnd = value; }
        public int brand { get => union3.brand; set => union3.brand = value; }
        public int freshness { get => union3.freshness; set => union3.freshness = value; }
        /// <summary>
        ///  random number, used for tile choice,
        /// randart colours, and other per-item
        /// random cosmetics. 0 = uninitialized
        /// </summary>
        public byte rnd;
        ///<summary> number of items </summary>
        public short quantity;
        ///<summary> item status flags </summary>
        public uint flags;

        /// <summary>
        /// The location of the item. Items in player inventory are indicated by
        /// pos (-1, -1), items in monster inventory by (-2, -2), and items
        /// in shops by (0, y) for y >= 5.
        /// </summary>
        public Vector2Int pos;
        /// <summary>
        /// For floor items, index in the env.item array of the next item in the
        /// pile. NON_ITEM for the last item in a pile. For items in player
        /// inventory, instead the index into you.inv. For items in monster
        /// inventory, equal to NON_ITEM + 1 + mindex. For items in shops,
        /// equal to ITEM_IN_SHOP.
        /// </summary>
        public short link;
        /// <summary>
        /// Inventory letter of the item. For equipment in the player's inventory,
        /// this will always be the same as index_to_letter(link), but consumables
        /// in the player's inventoy may use any letter. For items outside the
        /// player's inventory, equal to the slot letter the item had when it was
        /// last in the player's inventory.
        /// </summary>
        public short slot;

        public LevelId orig_place;
        public short orig_monnum;

        public string inscription;

        public CrawlHashTable props;

        public
            ItemDef()
        {
            this.base_type = EObjectClassType.OBJ_UNASSIGNED;
            this.sub_type = 0;
            this.plus = 0;
            this.plus2 = 0;
            this.special = 0; this.rnd = 0; this.quantity = 0; this.flags = 0;
            this.pos = Vector2Int.zero;
            this.link = NON_ITEM;
            this.slot = 0;
            this.orig_place = default;
            this.orig_monnum = 0
                        this.inscription = default;

        }

        public string name(EDescriptionLevelType descrip, bool terse = false,
                    bool ident = false, bool with_inscription = true,
                    bool quantity_in_words = false) ;
        public bool has_spells() ;
        public bool cursed() ;
        public colour_t get_colour() ;

        public bool is_type(int @base, int sub) 
            {
        return (int)base_type == @base && sub_type == sub;
    }

    /**
     * Find the index of an item in the env.item array. Results are undefined
     * if this item is not in the array!
     *
     * @pre The item is actually in the env.item array.
     * @return  The index of this item in the env.item array, between
     *          0 and MAX_ITEMS-1.
     */
    public int index() ;

public        int armour_rating() ;

        void clear()
        {
            
        }

        /**
         * Sets this item as being held by a given monster.
         *
         * @param mon The monster. Must be in env.mons!
         */
        public void set_holding_monster(Monster mon);

        /**
         * Get the monster holding this item.
         *
         * @return A pointer to the monster holding this item, null if none.
         */
        public Monster holding_monster() ;

        /** Is this item being held by a monster? */
        public bool held_by_monster() ;

        public bool defined() ;
        public bool appearance_initialized() ;
        public bool is_valid(bool info = false, bool error = false) ;

        /** Should this item be preserved as far as possible? */
        public bool is_critical() ;

        /** Is this item of a type that should not be generated enchanted? */
        public bool is_mundane() ;

        /** Is this item fully identified? */
        public bool is_identified() ;

        /// If this is a gem, what colour is it in console?
        public colour_t gem_colour() ;

private string name_aux(EDescriptionLevelType desc, bool terse, bool ident,
                    bool with_inscription) ;

    colour_t randart_colour() const;

    colour_t ring_colour() const;
    colour_t amulet_colour() const;

    colour_t rune_colour() const;

    colour_t weapon_colour() const;
    colour_t missile_colour() const;
    colour_t armour_colour() const;
    colour_t wand_colour() const;
    colour_t jewellery_colour() const;
    colour_t potion_colour() const;
    colour_t book_colour() const;
    colour_t miscellany_colour() const;
    colour_t talisman_colour() const;
    colour_t corpse_colour() const;
}
}
