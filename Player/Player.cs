using System;
using System.Collections.Generic;
using System.Numerics;
using cfg;
using Hlms.Gameplay;
using Hmls.Gameplay;
using Sirenix.OdinInspector.Demos.RPGEditor;
using Unity.Collections;
using UnityEngine;
using UnityEngine.TextCore;
using static Hmls.Gameplay.GameEnums;
using static UnityEngine.Rendering.ReloadAttribute;
using static UnityEngine.UI.ScrollRect;

namespace Hmls.Gameplay
{

    public class Player_static : Actor
    {
        public PlayerChrInfo chr_info;
        public string your_name;
        public SpeciesType species;
        public JobType char_class;
        public bool wizard;
        public bool explore;
        public bool suppress_wizard;
        public DateTime birth_time;

        public int elapsed_time;
        public int elapsed_time_at_last_input;

        public int hp,hp_max;
        public int hp_max_adj_temp,hp_max_adj_perm;
        public int magic_points, max_magic_points;
        public int mp_max_adj;

        public byte[] base_stats = new byte[6];
        public byte max_level;
        public int hit_points_regeneration;
        public int magic_points_regeneration;
        public uint experience;
        public uint total_experience;
        public int experience_level;
        public int gold;
        public int zigs_completed, zig_max;

        public PlayerEquipSet equipment;
        public int[,] force_autopickup = new int[EObjectClassType.NUM_OBJECT_CLASSES,MAX_SUBTYPES];
        public EMonsterType symbol;
        public ETransformation form, default_form;
        public byte cur_talisman;
        public ItemDef[] inv = new ItemDef[ENDOFPACK + 1];
        public NativeBitArray runes = new NativeBitArray(ERuneType.NUM_RUNE_TYPES);
        public int obtainable_runes;
        public NativeBitArray gems_found = new NativeBitArray(EGemType.NUM_GEM_TYPES);
        public NativeBitArray gems_shattered = new NativeBitArray(EGemType.NUM_GEM_TYPES);
        public NativeArray<int> gem_time_spent = new NativeArray<int>(EGemType.NUM_GEM_TYPES);
        public NativeBitArray spell_library = new NativeBitArray(ESpellType.NUM_SPELLS);
        public NativeBitArray hidden_spells = new NativeBitArray(ESpellType.NUM_SPELLS);
        public NativeArray<ESpellType> spells = new NativeArray<ESpellType>(ESpellType.MAX_KNOWN_SPELLS);
        public NativeHashSet<ESpellType> old_vehumet_gifts, vehumet_gifts;

        public byte spell_no;
        public GameChapter chapter;
        public bool royal_jelly_dead;
        public bool transform_uncancellable;
        public bool fishtail;

        public ushort pet_target;
        public NativeArray<int> duration = new NativeFixedArray<int>(NUM_DURATIONS);

        public bool apply_berserk_penalty;

        public int berserk_penalty;

        public NativeArray<int> attributes = new NativeFixedArray<int>(NUM_ATRRIBUTES);
        public NativeArray<int> last_timer_effect = new NativeFixedArray<int>(NUM_TIMERS);
        public NativeArray<int> next_timer_effect = new NativeFixedArray<int>(NUM_TIMERS);

        public bool pending_revival;
        public int lives;
        public int deaths;
        public NativeArray<byte> skills = new NativeArray<byte>(NUM_SKILLS);
        public NativeArray<TraningStatus> tain, tain_alt;
        public NativeArray<uint> training;
        public NativeBitArray can_currently_train;
        public NativeBitArray should_show_skill;

        public NativeArray<uint> skill_points;
        public NativeArray<uint> training_targets;
        public int experience_pool; // XP waiting to be applied
        public NativeArray<byte> skill_order;
        public NativeArray<uint> skill_manual_points;
        public bool auto_traning;
        public NativeList<SkillType> exercises, exercises_all;
        public NativeHashSet<SkillType> skills_to_hide, skills_to_show;

        public SkillMenuState skill_menu_do, skill_menu_view;

        public int skill_cost_level;
        public int exp_available; // xp pool ,scaled by 10 from you.experience
        public NativeFixedArray<int> exp_docked, exp_docked_total;
        public uint[,] item_description = new uint[6,MAX_SUBTYPES];
        public NativeFixedArray<UniqueItemStatusType> unique_items = new NativeFixedArray<UniqueItemStatusType>(MAX_UNRANDARTS);
        public byte octopus_king_rings;
        public UniqueCreatureList unique_creatures;
        public KillMaster kills;
        public EBranchType where_are_you;
        public int depth;
        public GodType religion;
        public string jiyva_second_name;
        public byte raw_piety, piety_hysteresis;
        public byte gift_timeout;
        public byte saved_good_god_piety;
        public GodType previous_good_god;

        byte[] penance = new byte[EGodType.NUM_GODS];
        
        FixedVector<uint8_t, NUM_GODS> penance;
        FixedVector<uint8_t, NUM_GODS> worshipped;
        FixedVector<short, NUM_GODS> num_current_gifts;
        FixedVector<short, NUM_GODS> num_total_gifts;
        FixedBitVector<NUM_GODS> one_time_ability_used;
        FixedVector<uint8_t, NUM_GODS> piety_max;

        FixedVector<uint8_t, NUM_MUTATIONS> mutation;
        FixedVector<uint8_t, NUM_MUTATIONS> innate_mutation;
        FixedVector<uint8_t, NUM_MUTATIONS> temp_mutation;
        FixedVector<uint8_t, NUM_MUTATIONS> sacrifices;

        FixedVector<uint8_t, NUM_ABILITIES> sacrifice_piety;

        FixedVector<int, NUM_BANES> banes;

        struct demon_trait
        {
            int level_gained;
            EMutationType mutation;
        };

        List<demon_trait> demonic_traits;

        int magic_contamination;

        List<uint32_t> seen_weapon = new List<uint32_t>(EWeaponType.NUM_WEAPONS);
        FixedVector<uint32_t, NUM_ARMOURS> seen_armour;
        FixedBitVector<NUM_MISCELLANY> seen_misc;
        FixedBitVector<NUM_TALISMANS> seen_talisman;

        byte normal_vision;        // how far the species gets to see
        byte current_vision;       // current sight radius (cells)

        HashSet<Vector2Int> rampage_hints; // TODO: move this somewhere else

        public int real_time() { return real_time_ms.Seconds; }
        public TimeSpan real_time_ms;       // real time played
        public TimeSpan real_time_delta;    // real time since last command

        public int num_turns;            // number of turns taken
        public int exploration;          // levels explored (16.16 bit real number)

        public int last_view_update;     // what turn was the view last updated?

        // Warning: these two are quite different.
        //
        // The spell table is an index to a specific spell slot (you.spells).
        // The ability table lists the ability (ABIL_*) which prefers that letter.
        //
        // In other words, the spell table contains hard links and the ability
        // table contains soft links.
        FixedVector<int, 52> spell_letter_table;   // ref to spell by slot
        FixedVector<EAbilityType, 52> ability_letter_table; // ref to abil by enum

        // Maps without allow_dup that have been already used.
        public HashSet<string> uniq_map_tags;
        public HashSet<string> uniq_map_names;
        public HashSet<string> uniq_map_tags_abyss;
        public HashSet<string> uniq_map_names_abyss;
        // All maps, by level.
        public Dictionary<LevelId, List<string>> vault_list;

        // The randomly chosen orb type to populate Zot with on this seed.
        public EMonsterType zot_orb_monster;
        // And whether the player has gained knowledge of this by seeing a Zot statue.
        bool zot_orb_monster_known;

        public PlaceInfo global_info;

        public LevelXPInfo global_xp_info;

        public PietyInfo piety_info;

        quiver::ammo_history m_quiver_history;

        quiver::action_cycler quiver_action;

        // monsters mesmerising player; should be protected, but needs to be saved
        // and restored.
        public List<mid_t> beholders;

        // monsters causing fear to the player; see above
        public List<mid_t> fearmongers;

        // Delayed level actions. This array is never trimmed, as usually D:1 won't
        // be loaded again until the very end.
        public List<daction_type> dactions;

        // Path back from portal levels.
        public List<level_pos> level_stack;

        // The player's knowledge about item types.
        id_arr type_ids;

        // The version the save was last played with.
        string prev_save_version;

        // The biggest assigned monster id so far.
        mid_t last_mid;

        // Count of various types of actions made.
        public Dictionary<(caction_type, int), int[]> action_count;

        // Which branches have been noted to have been left during this game.
        public NativeBitArray branches_left;

        // For now, only control the speed of abyss morphing.
        public int abyss_speed;

        // Prompts or actions the player must answer before continuing.
        // A stack -- back() is the first to go.
        public List<(uncancellable_type, int)> uncancel;

        // Hash seed for deterministic stuff.
        public ulong game_seed;
        public bool fully_seeded; // true on all games started since 0.23 seeding changes
        public bool deterministic_levelgen; // true if a game was started with incremental
                                     // or full pregen.

        // -------------------
        // Non-saved UI state:
        // -------------------
        mid_t prev_targ;
        public Vector2Int prev_grd_targ;
        // Examining spell library spells for Sif Muna's ability
        bool divine_exegesis;

        // Coordinates of last travel target; note that this is never used by
        // travel itself, only by the level-map to remember the last travel target.
        short travel_x, travel_y;
        public LevelId travel_z;

        public RunRest running;                    // Nonzero if running/traveling.

        public bool received_weapon_warning;
        public bool received_noskill_warning;
        public bool wizmode_teleported_into_rock;

        // This should really be unique_ptr, but that causes issues since files.cc
        // uses the default constructor of `player`.
        public List<Delay> delay_queue; // pending actions

        public float last_keypress_time;

        public bool wizard_vision;
        public Dictionary<ESkillType, byte> skill_boost; // Skill bonuses.
        public bool digging;

        // The last spell cast by the player.
        public ESpellType last_cast_spell;
        public Dictionary<int, int> last_pickup;
        public int last_unequip;

        // ---------------------------
        // Volatile (same-turn) state:
        // ---------------------------
        public bool turn_is_over; // player has performed a timed action

        // In the middle of updating monsters upon returning to an explored floor.
        public bool doing_monster_catchup;

        // If true, player is headed to the Abyss.
        public bool banished;
        public string banished_by;

        // Position from which the player made an involuntary shout this turn.
        // (To reduce message spam when encountering many monsters at once.)
        public Vector2Int shouted_pos;

        // If true, player has triggered a trap effect by exploring.
        public bool trapped;

        // TODO burn this API with fire
        public bool wield_change;          // redraw weapon
        public bool gear_change;           // redraw equip bar
        public bool redraw_quiver;         // redraw quiver
        public bool redraw_noise;

        public bool redraw_title;
        public bool redraw_hit_points;
        public bool redraw_magic_points;
        public List<bool> redraw_stats;
        public bool redraw_doom;
        public bool redraw_contam;
        public bool redraw_experience;
        public bool redraw_armour_class;
        public bool redraw_evasion;
        public bool redraw_status_lights;

        public Color flash_colour;
        public Targeter flash_where;

        public int time_taken;

        // the loudest noise level the player has experienced in los this turn
        public int los_noise_level;
        public int los_noise_last_turn;

        // Set when the character is going to a new level, to guard against levgen
        // failures
        public EDungeonFeatureType transit_stair;
        public bool entering_level;

        public int escaped_death_cause;
        public string escaped_death_aux;

        public int turn_damage;   // cumulative damage per turn
        public mid_t damage_source; // death source of last damage done to player
        public int source_damage; // cumulative damage for you.damage_source

        // List of monsters the player has performed specific types of once-per-turn
        // effects against.
        public List<(mid_t,reprisal_type)> reprisals;

        // List of triggered actions that can happen a limited number of times a turn.
        public NativeArray<int, NUM_PLAYER_TRIGGER_TYPES> triggers_done;

        // Whether some form of attack was attempted at least once on the current
        // turn (which can include failing due to fumbling in water, failing to
        // reach past allies, or moving too fast for a martial attack to succeed).
        public bool attempted_attack;

        // When other levels are loaded (e.g. viewing), is the player on this level?
        public bool on_current_level;

        // View code clears and needs new data in places where we can't announce
        // the portal right away; delay the announcements then.
        public int seen_portals;

        // Number of viewport refreshes.
        public uint frame_no;


        // ---------------------
        // The save file itself.
        // ---------------------
        public Package save;

        
    protected List<PlaceInfo> branch_info;
        protected Dictionary<LevelId, LevelXPInfo> level_xp_info;



        public Player();
        
        

        void init_from_save_info(const player_save_info &s);

    public void init_skills()
        {
            auto_training = !(Options.default_manual_training);
            skills.init(0);
            train.init(TRAINING_DISABLED);
            train_alt.init(TRAINING_DISABLED);
            training.init(0);
            can_currently_train.reset();
            skill_points.init(0);
            skill_order.init(MAX_SKILL_ORDER);
            skill_manual_points.init(0);
            training_targets.init(0);
            exercises.clear();
            exercises_all.clear();
        }

        // Set player position without updating view geometry.
        void set_position(in Vector2Int c);

    public override bool move_to(in Vector2Int newpos, EMovementType flags = EMovementType.MV_DEFAULT,
                 bool defer_finalisation = false) ;
    public override void finalise_movement(Actor to_blame = null);

    // Move the player during an abyss shift.
    void shiftto(in Vector2Int c);
    public override bool blink_to(in Vector2Int c, bool quiet = false);

    public void set_level_visited(in LevelId level);
    public bool level_visited(in LevelId level);

    public int stat(EStatType stat, bool nonneg = true, bool innate_only = false) ;
        public int strength(bool nonneg = true);
        public int intel(bool nonneg = true);
        public int dex(bool nonneg = true);

        public int piety();

        public bool in_water();
        public bool in_liquid();
        public bool can_swim(bool permanently = false);
        public bool can_water_walk();
        public int visible_igrd(in Vector2Int pos);
        public override int rampaging() ;
    public override bool is_banished();
    public bool is_sufficiently_rested(bool starting = false) ; // Up to rest_wait_percent HP and MP.
        public override bool is_web_immune();
    public override bool is_binding_sigil_immune();
    public bool cannot_speak();
        public override bool invisible();
    public override bool can_see_invisible() ;
    public bool innate_sinv();
        public override bool visible_to(Actor looker);
    public override bool can_see(Actor a);
    public EUndeadStateType undead_state(bool temp = true);
        public override bool nightvision() ;
    public bool may_pruneify();
        public override int reach_range(bool include_weapon = true);
    public override bool see_cell(in Vector2Int p);

    // Is c in view but behind a transparent wall?
    public bool trans_wall_blocking(in Vector2Int c) ;

        public override bool is_icy();
    public override bool is_fiery();
    public override bool is_skeletal();

    public override int heads(){ return 1; }

    public bool spellcasting_unholy();

        // Dealing with beholders. Implemented in behold.cc.
        public void add_beholder(Monster mon, bool forced = false, int dur = 0);
        public bool beheld();
        public bool beheld_by(Monster mon) ;
        public Monster get_beholder(Vector2Int pos) ;
        public Monster get_any_beholder();
        public void remove_beholder(Monster mon);
        public void clear_beholders();
        public void update_beholders();
        public void update_beholder(Monster mon);
        public bool possible_beholder(Monster mon) ;

        // Dealing with fearmongers. Implemented in fearmonger.cc.
        public bool add_fearmonger(Monster mon);
        public bool afraid();
        public bool afraid_of(Monster mon) ;
        public Monster get_fearmonger(in Vector2Int pos);
        public Monster get_any_fearmonger() ;
        public void remove_fearmonger(Monster mon);
        public void clear_fearmongers();
        public void update_fearmongers();
        public void update_fearmonger(Monster mon);

        public bool made_nervous_by(Monster mons);
        public bool is_nervous();

        public override EKillCategory kill_alignment();

    public override bool has_spell(ESpellType spell);
    public bool has_any_spells() ;

    public string shout_verb(bool directed = false) ;
    public int shout_volume() ;

    public int base_ac_from(ItemDef armour, int scale = 1,bool include_form = true) ;

    public int corrosion_amount() ;

    public override int inaccuracy() ;

    // actor
    public override int mindex();
    public override int get_hit_dice() ;
    public override int get_experience_level();
    public int get_max_xl();
    public override bool is_player()
    {
        return true;
    }
public override Monster as_monster()  { return null; }
public override Player as_player() { return this; }

public override    EGodType deity();
public override bool alive();
public override bool alive_or_reviving() ;
public override bool is_summoned() { return false; };
public override bool was_created_by(int) { return false; };
        public override bool was_created_by(Actor actor, int spell= ESpellType.SPELL_NO_SPELL) { return false; };
public override bool is_firewood() { return false; };
public override bool is_peripheral() { return false; };

public override bool swimming() ;
public override bool floundering() ;
public override bool extra_balanced() ;
public bool slow_in_water() ;
public override bool can_pass_through_feat(EDungeonFeatureType grid) ;
public override bool can_burrow() ;
public override bool is_habitable_feat(EDungeonFeatureType actual_grid);
public override uint body_size(EPartSizeType psize = EPartSizeType.PSIZE_TORSO,bool isbase = false) ;
public EBrandType damage_brand(ItemDef weapon) ;
public EVorpalDamageType damage_type(ItemDef weapon) ;
public override RandomVar attack_delay(ItemDef projectile = null) ;
public override RandomVar melee_attack_delay() ;
public RandomVar attack_delay_with(ItemDef weapon, bool melee_only = false) ;
public override int constriction_damage(EConstrictType typ);

public override int has_claws(bool allow_tran = true) ;
public bool has_usable_claws(bool allow_tran = true) ;
public int has_talons(bool allow_tran = true) ;
public bool has_usable_talons(bool allow_tran = true) ;
public int has_hooves(bool allow_tran = true) ;
public bool has_usable_hooves(bool allow_tran = true) ;
public int has_fangs(bool allow_tran = true) ;
public int has_usable_fangs(bool allow_tran = true) ;
public bool has_tail(bool allow_tran = true) ;
public bool has_usable_offhand() ;
public int has_pseudopods(bool allow_tran = true) ;
public int has_usable_pseudopods(bool allow_tran = true) ;
public int has_tentacles(bool allow_tran = true) ;
public int has_usable_tentacles(bool allow_tran = true) ;

// Information about player mutations. Implemented in mutation.cc
public int get_base_mutation_level(EMutationType mut, bool innate = true, bool temp = true, bool normal = true) ;
public int get_mutation_level(EMutationType mut, bool active_only = true) ;
public int get_innate_mutation_level(EMutationType mut) ;
public int get_temp_mutation_level(EMutationType mut) ;

public int get_training_target(in ESkillType sk) ;
public bool set_training_target(in ESkillType sk, double target, bool announce = false);
public bool set_training_target(in ESkillType sk, int target, bool announce = false);
public void clear_training_targets();

public bool has_temporary_mutation(EMutationType mut) ;
public bool has_innate_mutation(EMutationType mut) ;
public bool has_mutation(EMutationType mut, bool active_only = true) ;
public bool has_bane(EBaneType bane) ;

public bool has_any_mutations() ;
public int how_mutated(bool normal = true, bool silver = false, bool all_innate = false,
                      bool temp = false, bool levels = true) ;

public override int wearing(EObjectClassType obj_type, int sub_type,bool count_plus = 0, bool check_attuned = false) ;
public override int wearing_ego(EObjectClassType obj_type, int ego) ;
public override int scan_artefacts(artefact_prop_type which_property,List<ItemDef> matches = null) ;
public override bool unrand_equipped(int unrand_index, bool include_melded = false) ;

public bool weapon_is_good_stab(ItemDef weapon = null) const;
public bool has_good_stab() ;

public int infusion_amount() ;

public override ItemDef weapon(int which_attack = -1);
public override ItemDef body_armour() ;
public override ItemDef shield();
public override ItemDef offhand_item();
public override ItemDef offhand_weapon() ;
public ItemDef active_talisman() ;

public override EHandsReqdType hands_reqd(ItemDef item,bool isbase = false) ;

public bool can_wear_barding(bool temp = false) ;

public override string name(EDescriptionLevelType type, bool force_visible = false,bool force_article = false) ;
public override string pronoun(EPronounType pro, bool force_visible = false) ;
public override string conj_verb(string verb) ;
public string base_hand_name(bool plural, bool temp, out bool can_plural) ;
public override string hand_name(bool plural, out bool can_plural) ;
public string hands_verb(string plural_verb) ;
public string hands_act(in string plural_verb, in string object) ;
public override string foot_name(bool plural, out bool can_plural ) ;
public override string arm_name(bool plural,out  bool can_plural );
public int arm_count() ;
public string unarmed_attack_name(string default_name = "Nothing wielded") ;

public override bool fumbles_attack() ;

public override void attacking(Actor other) ;
public override bool can_go_berserk();
public bool can_go_berserk(bool intentional, bool potion = false,bool quiet = false, string reason =null,bool temp = true) ;
public override bool go_berserk(bool intentional, bool potion = false) ;
public override bool berserk() ;
public override bool can_mutate() ;
public override bool can_safely_mutate(bool temp = true) ;
public bool is_lifeless_undead(bool temp = true) ;
public override bool can_polymorph() ;
public override bool has_blood(bool temp = true) ;
public override bool has_bones(bool temp = true) ;
public bool can_drink(bool temp = true) ;
public override bool is_stationary() ;
public override bool malmutate(Actor source, string reason = "") ;
public override bool polymorph(int dur) ;
public override bool doom(int amount) ;
public void backlight();
public override void banish(Actor agent, string who = "",bool force = false) ;
public override void blink(bool ignore_stasis = false) ;
public override void teleport(bool right_now = false,bool wizard_tele = false) ;

public override void expose_to_element(EBeamType element, int strength = 0,Actor source = null,bool slow_cold_blood = true) ;
public override void god_conduct(EConductType thing_done, int level) ;

public override bool poison(Actor agent, int amount = 1, bool force = false) ;
public override bool sicken(int amount) ;
public override void paralyse(Actor agent, int str, string source = "") ;
public override void petrify(Actor agent, bool force = false) ;
public override bool fully_petrify(bool quiet = false) ;
public override bool vex(Actor who, int dur, string source = "", string special_msg = "") ;
public void give_stun_immunity(int duration);
public override void slow_down(Actor who, int str) ;
public override void confuse(Actor who, int strength) ;
public override void weaken(Actor attacker, int pow) ;
public override void diminish(Actor attacker, int pow) ;
public override bool strip_willpower(Actor attacker, int dur, bool quiet = false) ;
public override bool drain_magic(Actor attacker, int pow) ;
public override void daze(int duration) ;
public void end_daze();
public void vitrify(Actor attacker, int duration, bool quiet = false) ;
public override bool floodify(Actor attacker, int duration, string substance = "water") ;
public override bool heal(int amount) ;
public override bool drain(Actor who, bool quiet = false, int pow = 3) ;
public override void splash_with_acid(Actor evildoer) ;
public override bool corrode(Actor source = null,string corrosion_msg = "the acid",int amount = 4) ;
public void sentinel_mark(bool trap = false);
public override int hurt(Actor attacker, int amount,EBeamType flavour = EBeamType.BEAM_MISSILE,
    EKillMethodType kill_type = EKillMethodType.KILLED_BY_MONSTER,
         string source = "",string aux = "",
         bool cleanup_dead = true,
         bool attacker_effects = true) ;

public override bool wont_attack() { return true; }
public override EMonAttitudeType temp_attitude() { return EMonAttitudeType.ATT_FRIENDLY; }
        public override EMonAttitudeType real_attitude() { return EMonAttitudeType.ATT_FRIENDLY; }

public override EMonsterType mons_species(bool zombie_base = false) ;

public override EMonHolyType holiness(bool temp = true, bool incl_form = true) ;
public override bool undead_or_demonic(bool temp = true) ;
public override bool evil() ;
public override bool is_holy() ;
public override bool is_nonliving(bool temp = true, bool incl_form = true) ;
public override int how_chaotic(bool check_spells_god) ;
public override bool is_unbreathing() ;
public override bool is_insubstantial() ;
public override bool is_amorphous() ;
public override int res_corr() ;
public override bool res_damnation() { return false; };
public override int res_fire() ;
public override int res_steam() ;
public override int res_cold();
public override int res_elec() ;
public override int res_poison(bool temp = true) ;
public override bool res_miasma(bool temp = true) ;
public override bool res_water_drowning() ;
public override bool res_sticky_flame() ;
public override int res_holy_energy() ;
public override int res_foul_flame() ;
public override int res_negative_energy(bool intrinsic_only = false) ;
public override bool res_torment() ;
public override bool res_polar_vortex() ;
public override bool res_petrify(bool temp = true) ;
public override bool res_constrict() ;
public override int res_blind() ;
public override int willpower() ;
public override bool no_tele(bool blink = false, bool temp = true) ;
public string no_tele_reason(bool blink = false, bool temp = true) ;
public override int slaying(bool throwing = false, bool random = true) ;
public override bool antimagic_susceptible() ;

public override bool clarity(bool items = true) ;
public override bool faith(bool items = true) ;
public override bool reflection(bool items = true) ;
public override bool stasis() ;
public override bool cloud_immune(bool items = true) ;
public override bool sunder_is_ready() ;

public override bool airborne() ;
public bool permanent_flight(bool include_equip = true) ;
public bool racial_permanent_flight() ;
public int get_noise_perception(bool adjusted = true) ;
public override bool is_dragonkind() ;

public bool can_be_paralysed() ;
public override bool paralysed() ;
public override bool cannot_move() ;
public override bool cannot_act() ;
public override bool helpless() ;
public override bool confused() ;
public override bool is_silenced() ;

public override bool caught() ;
public override void struggle_against_net() ;
public override bool trap_in_web() ;
public override bool trap_in_net(bool real, bool quiet = false) ;
public override void stop_being_caught(bool drop_net = false) ;

public override bool backlit(bool self_halo = true, bool temp = true) ;
public override bool umbra() ;
public override int halo_radius() ;
public override int silence_radius() ;
public override int demon_silence_radius() ;
public override int liquefying_radius() ;
public override int umbra_radius() ;
public override bool petrifying() ;
public override bool petrified() ;
public override bool liquefied_ground() ;
public override bool incapacitated() 
    {
        return base.incapacitated();
    }
    public bool immune_to_hex(ESpellType hex) ;

public override bool asleep() ;
public override void put_to_sleep(Actor source, int duration = 0, bool hibernate = false) ;
public void wake_up(bool break_sleep = true, bool break_daze = true);
public override int beam_resists(Bolt beam, int hurted, bool doEffects, string source);
public override bool can_feel_fear(bool include_unknown) ;
public override bool resists_dislodge(string eventname = "") ;

public override bool can_throw_large_rocks() ;
public bool can_smell() ;
public override bool can_sleep(bool holi_only = false) ;

        // armour class
public int racial_ac(bool temp) ;
public int base_ac(int scale) ;
public override int armour_class() ;
public override int gdr_perc(bool random = true) ;
public override int evasion(bool ignore_temporary = false,Actor attacker = null) ;
public int evasion_scaled(int scale, bool ignore_temporary = false,Actor attacker = null) ;

public override int stat_hp() { return hp; }
    public override int stat_maxhp() { return hp_max; }
    public override int stealth() { return Player.player_stealth(); }

    public override bool shielded() ;
public override int shield_bonus() ;
public override int shield_bypass_ability(int tohit) ;
public override void shield_block_succeeded(Actor attacker) ;
public override int missile_repulsion() ;

// Combat-related adjusted penalty calculation methods
public int unadjusted_body_armour_penalty(bool archery = false) ;
public int adjusted_body_armour_penalty(int scale = 1, bool archery = false) ;
public int adjusted_shield_penalty(int scale = 1) ;

// Calculate the bonus (or penalty) the player has to their defenses from
// temporary effects.
public int temp_ac_mod() ;
public int temp_ev_mod() ;
public int temp_sh_mod() ;

// Calculates total permanent AC/EV/SH if the player was/wasn't wearing a
// given item, along with the fail rate on all their known spells.
public void preview_stats_with_specific_item(int scale, ItemDef new_item,ref int ac,ref int ev,ref int sh,
                                      FixedVector<int, MAX_KNOWN_SPELLS>* fail);
public void preview_stats_without_specific_item(int scale, const ItemDef& item_to_remove,
                                         int* ac, int* ev, int* sh,
                                         FixedVector<int, MAX_KNOWN_SPELLS>* fail);
public void preview_stats_in_specific_form(int scale, const ItemDef& talisman,
                                    int* ac, int* ev, int* sh,
                                    FixedVector<int, MAX_KNOWN_SPELLS>* fail);

public bool wearing_light_armour(bool with_skill = false) ;
        public override int skill(ESkillType skill, int scale = 1, bool real = false,
           bool temp = true) ;

public override bool do_shaft() ;
public bool shaftable() ;

public bool can_do_shaft_ability(bool quiet = false) ;
public bool do_shaft_ability();

        public bool can_potion_heal(bool temp = true);
        public int scale_potion_healing(int healing_amount);
        public int scale_potion_mp_healing(int healing_amount);

        public void be_agile(int pow);

        public int rev_percent() ;
        public int rev_tier() ;
        public void rev_up(int time_taken);
        public void rev_down(int time_taken);

        public bool allies_forbidden();

        public void track_reprisal(EReprisalType type, mid_t target_mid);
        public bool did_reprisal(EReprisalType type, mid_t target_mid);

        public void did_trigger(EPlayerTriggerType trigger);

        // TODO: move this somewhere else
        public void refresh_rampage_hints();

        ////////////////////////////////////////////////////////////////

        public PlaceInfo get_place_info() ; // Current place info
        public PlaceInfo  get_place_info(EBranchType branch) ;
public void clear_place_info();

        public LevelXPInfo get_level_xp_info();
        public LevelXPInfo get_level_xp_info(const LevelId &lev);

public void goto_place(in LevelId level);

        public void set_place_info(PlaceInfo info);
        // Returns copies of the PlaceInfo; modifying the vector won't
        // modify the player object.
        public List<PlaceInfo> get_all_place_info(bool visited_only = false,
                                     bool dungeon_only = false) ;

        public void set_level_xp_info(ref LevelXPInfo xp_info);
        public List<LevelXPInfo> get_all_xp_info(bool must_have_kills = false) ;

        public bool did_escape_death() ;
        public void reset_escaped_death();

        public void add_gold(int delta);
        public void del_gold(int delta);
        public void set_gold(int amount);

        public void increase_duration(EDurationType dur, int turns, int cap = 0, string msg = null);
        public void set_duration(EDurationType dur, int turns, int cap = 0,string msg = null);

public override bool attempt_escape() ;
public int usable_tentacles() ;
public override bool has_usable_tentacle() ;

public bool form_uses_xl() ;

public override void clear_constricted() ;

        public int armour_class_scaled(int scale) ;

        public int ac_changes_from_mutations() ;

protected void _removed_beholder(bool quiet = false);
protected bool _possible_beholder(Monster mon) const

public void _removed_fearmonger(bool quiet = false);
public bool _possible_fearmonger(Monster mon);

    }


    public struct PlayerChrInfo
    {
        public string chr_species_name;
        public string chr_class_name;
        public string chr_god_name;
    }


  
}

