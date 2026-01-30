using System.Collections.Generic;
using System.Numerics;
using Unity.VisualScripting;
using UnityEngine;

namespace Hmls.Gameplay
{

    public class Bolt
    {
        public Bolt();

        // INPUT parameters set by caller
        public ESpellType origin_spell = ESpellType. SPELL_NO_SPELL; // may remain SPELL_NO_SPELL for
                                                         // non-spell beams.
        public int range = -2;
        public char32_t glyph = '*';           // missile gfx
        public Color colour = Color.black;
        public EBeamType flavour = EBeamType.BEAM_MAGIC;
        public EBeamType real_flavour = EBeamType.BEAM_MAGIC; // for random and chaos beams this
                                                    // will remain the same while flavour
                                                    // changes
        public bool drop_item = false;     // should drop an item when done
        public Vector2Int source = Vector2Int.zero;           // beam origin
        public Vector2Int target = Vector2Int.zero;           // intended target
        public DiceDef damage = DiceDef.zero;
        public int ench_power = 0, hit = 0;
        public EKillerType thrower = EKillerType.KILL_NON_ACTOR;   // what kind of thing threw this?
        public int ex_size = 0;           // explosion radius (0==none)

        public uint source_id = mid_t.MID_NOBODY;// The mid of the source (remains
                                            // MID_NOBODY if not coming from a player
                                            // or a monster).
        public string source_name = "";      // The name of the source, should it
                                             // be different from agent->name(),
                                             // or if the actor dies prematurely.
        public string name = "";
        public string short_name = "";
        public string hit_verb = "";         // The verb to use when this beam hits
                                             // something. If not set, will use
                                             // "engulfs" if an explosion or cloud
                                             // and "hits" otherwise.
        public int loudness = 0;          // Noise level on hitting or exploding.
        public string hit_noise_msg = "";    // Message to give player for each hit
                                             // monster that isn't in view.
        public string explode_noise_msg = "";  // Message to give player if the explosion
                                               // isn't in view.
        public bool pierce = false;        // Can the beam pass through a target and
                                           // hit another target behind the first?
        public bool is_explosion = false;
        public bool is_death_effect = false; // effect of e.g. ballistomycete spore
        public bool aimed_at_spot = false; // aimed at (x, y), should not cross
        public bool stop_at_allies = false; // Should beam automatically stop before reaching allies
        public bool safe_to_user = false;  //
        public string aux_source = "";       // source of KILL_NON_ACTOR beams

        public bool affects_nothing = false; // should not hit monsters or features

        public bool effect_known = true;   // did we _know_ this would happen?
        public bool effect_wanton = false; // could we have guessed it would happen?

        public bool no_saving_throw = false;   // whether to ignore any saving throw
                                               // this beam might otherwise have
        public int draw_delay = 15;       // delay used when drawing beam.
        public int explode_delay = 50;    // delay when drawing explosions.
        public bool redraw_per_cell = true; // whether to force a redraw after every cell
                                            // drawn during an animation. Not for
                                            // explosions.
                                            // TODO: why can't this behavior follow
                                            // from draw_delay == 0?

        public Bolt special_explosion = null; // For exploding with a different
                                              // flavour/damage/etc than the beam
                                              // itself.
                                              // Do we draw animations?
        public bool animate;
        public AcType ac_rule = AcType.normal;   // How defender's AC affects damage.


        // OUTPUT parameters (tracing, ID)
        public bool obvious_effect = false; // is this a non-enchantment, or did it already
                                            // show some effect or message? (Otherwise, we'll
                                            // print the canned 'nothing happened.)

        public bool seen = false;          // Has player seen the beam?
        public bool heard = false;         // Has the player heard the beam?

        public List<Vector2Int> path_taken = new(); // Path beam took.

        // INTERNAL use - should not usually be set outside of beam.cc
        public int extra_range_used = 0;
        public bool aimed_at_feet = false;   // this was aimed at self!
        public bool msg_generated = false;   // an appropriate msg was already mpr'd
        public bool noise_generated = false; // a noise has already been generated at this pos
        public bool passed_target = false;   // Beam progressed beyond target.
        public bool in_explosion_phase = false; // explosion phase (as opposed to beam phase)
        public EMonAttitudeType attitude = EMonAttitudeType.ATT_HOSTILE; // attitude of whoever fired the Bolt
        public int foe_ratio = 0;           // 100* foe ratio (see mons_should_fire())
        public Dictionary</*mid*/uint, int> hit_count;   // how many times targets were affected
        public int foes_hurt = 0;               // number of foes actually hurt
        public int foes_helped = 0;             // number of foes actually helped
        public int friends_hurt = 0;            // number of friends actually hurt
        public int friends_helped = 0;          // number of friends actually helped

        // Ranged attack to perform on each actor reached (for ranged attack beams)
        public RangedAttack ranged_atk = null;

        public BeamTracer tracer = null;

        public bool chose_ray = false;       // do we want a specific ray?
        public bool overshoot_prompt = true; // warn when an ally is past the target
        public bool friendly_past_target = false; // we fired and found something past the target

        public int bounces = 0;        // # times beam bounced off walls
        public Vector2Int bounce_pos = Vector2Int.zero; // position of latest wall bounce,
                                                        // reset if a reflection happens

        public Vector2Int last_affected_actor_pos = Vector2Int.zero;;   // position of the last actor affected by this beam

        public int reflections = 0;        // # times beam reflected off shields
        public uint reflector = mid_t.MID_NOBODY; // latest thing to reflect beam

        public bool use_target_as_pos = false; // pos() should return ::target()

        public RayDef ray;             // shoot on this specific ray

        // only used if USE_TILE is defined
        public ulong tile_beam = 0;
        public ulong tile_explode = 0;

        private bool can_see_invis = false;
        private bool nightvision = false;

        private bool can_trigger_bullseye = false;

        public bool is_enchantment(); // no block/dodge, use willpower
        public void set_target(Dist targ);
        public void set_agent(Actor agent);
        public void setup_retrace();
        public void precalc_agent_properties();

        // Returns YOU_KILL or MON_KILL, depending on the source of the beam.
        public EKillerType killer();

        public EKillCategory whose_kill();

        public Actor agent(bool ignore_reflections = false);

        public void fire();
        public void fire(BeamTracer tracer);
        public void fire_as_ranged_attack(RangedAttack atk);

        // Returns member short_name if set, otherwise some reasonable string
        // for a short name, most likely the name of the beam's flavour.
        public string get_short_name();
        public string get_source_name();

        public bool visible();

        public bool can_affect_actor(Actor act);
        public bool can_affect_wall(in Vector2Int p, bool map_knowledge = false);
        public bool harmless_to_player();
        public bool ignores_monster(Monster mon);
        public bool ignores_player();
        public bool can_knockback(int dam = -1);
        public bool can_pull(Actor act, int dam = -1);
        public bool god_cares(); // Will the god be unforgiving about this beam?
        public bool is_harmless(Monster mon);
        public bool nasty_to(Monster mon);
        public bool nice_to(MonsterInfo mi);
        public bool has_saving_throw();

        public void draw(in Vector2Int p, bool force_refresh = true);

        // Various explosion-related stuff.
        public bool explode(bool show_more = true, bool hole_in_the_middle = false);
        public bool explode(BeamTracer tracer, bool show_more = true, bool hole_in_the_middle = false);
        public void refine_for_explosion(string explode_msg = "");
        public bool explosion_draw_cell(in Vector2Int p);
        public void explosion_affect_cell(in Vector2Int p);
        public void determine_affected_cells(ExplosionMap m, in Vector2Int delta,
                                      int count, int r, bool stop_at_statues, bool stop_at_walls);
        public void special_explode();

        public bool self_targeted();

        public Vector2Int get_last_affected_pos(int step = 0);

        // Setup.
        public void fake_flavour();
        private void do_fire();
        private void initialise_fire();

        // Lots of properties of the beam.
        public Vector2Int pos();
        public Vector2Int leg_source();
        public ECloudType get_cloud_type();
        public int get_cloud_pow() const;
        public int get_cloud_size(bool min = false, bool max = false);
        public bool is_blockable();
        public bool is_omnireflectable();
        public bool is_fiery();
        public bool can_burn_trees();
        public bool is_bouncy(EDungeonFeatureType feat);
        public bool stop_at_target();
        public bool is_reflectable(Actor whom);
        public bool found_player();
        public bool need_regress();
        public bool is_big_cloud(); // expands into big_cloud at endpoint
        public int range_used_on_hit();
        public bool bush_immune(Monster mons);
        public bool at_blocking_monster();
        public int apply_lighting(int base_hit, Actor target);

        public void do_ranged_attack(Actor target);

        private HashSet<string> message_cache;
        private void emit_message(string msg);

        private int apply_AC(Actor victim, int hurted);
        private bool determine_damage(Monster mon, ref int preac, ref int postac, ref int final);

        // Functions which handle actually affecting things. They all
        // operate on the beam's current position (i.e., whatever pos()
        // returns.)
        private void step();
        public void affect_cell();
        public void affect_endpoint();
        public void affect_endpoint(BeamTracer& tracer);
        private void affect_wall();
        private void digging_wall_effect();
        private void sporangium_wall_effect();
        private void burn_wall_effect();
        private void affect_ground();
        private void affect_place_clouds();
        private void affect_place_explosion_clouds();
        private int range_used(bool leg_only = false);
        private void finish_beam();
        private void drop_object();

        // These methods make the beam affect a specific actor, not
        // necessarily what's at pos().
        public void affect_actor(Actor act);

        // for monsters
        private void affect_monster(Monster m);
        private void kill_monster(Monster m);
        private bool check_for_friendly_past_target(Monster mon);
        private bool attempt_block(Monster mon);
        private void update_hurt_or_helped(Monster mon);
        private void enchantment_affect_monster(Monster mon);
        public EMonResistType try_enchant_monster(Monster mon, ref int res_margin);
        public EMonResistType apply_enchantment_to_monster(Monster mon);
        public void apply_beam_conducts();
        private void apply_bolt_paralysis(Monster mons);
        private void apply_bolt_petrify(Monster mons);
        private void handle_enchant_chaining(Vector2Int centre);
        private void monster_post_hit(Monster mon, int dmg);
        // for players
        private void affect_player();
        private bool misses_player();
        public void affect_player_enchantment(bool resistible = true);
        private void internal_ouch(int dam);
        // for both
        private void knockback_actor(Actor act, int dam);
        private void pull_actor(Actor act, int dam);

        // tracers
        private void tracer_affect_player();
        private void tracer_affect_monster(Monster mon);
        private void tracer_enchantment_affect_monster(Monster mon);
        private void tracer_nonenchantment_affect_monster(Monster mon);
        private bool has_relevant_side_effect(Monster mon);

        // methods to change the path
        private void bounce();
        private void reflect();
        public void choose_ray();

        public bool is_tracer() { return tracer != null; }
        public void set_is_tracer(bool value);
    }
}
