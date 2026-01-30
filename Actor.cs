using System;
using System.Collections.Generic;
using System.Diagnostics;
using Bmc.Core;
using Hlms.Gameplay;
using UnityEngine;
using Debug = UnityEngine.Debug;


namespace Hmls.Gameplay
{

    public struct mid_t
    {

        public const uint
            MID_NOBODY = 0x00000000,
            MID_PLAYER = 0xffffffff,
            MID_ANON_FRIEND = (0xffff0000),
            MID_YOU_FAULTLESS = (0xffff0001),
            MID_PLAYER_SHADOW_DUMMY = (0xffff0002),
            /// Upper bound on the number of monsters that can ever exist in a game.
            MID_FIRST_NON_MONSTER = MID_ANON_FRIEND;

    }

    public abstract class Actor
    {
        public EMonsterType type;
        public uint mid;

        public abstract int mindex();
        public abstract bool is_player();
        public bool is_monster() => !is_player();
        public abstract Monster as_monster();
        public abstract Player as_player();
        public abstract EKillCategory kill_alignment();
        public abstract EGodType deity();
        public abstract bool alive();
        public abstract bool alive_or_reviving();
        public abstract bool is_summoned();
        public abstract bool wac_created_by(int summon_type);
        public abstract bool was_created_by(Actor summoner, int summon_type = (int)ESpellType.SPELL_NO_SPELL);

        public abstract bool is_firewood();
        public abstract bool is_peripheral();

        public abstract bool move_to(in Vector2Int newpos, EMovementType flags = EMovementType.MV_DEFAULT,
                             bool defer_finalisation = false);
        public abstract void finalise_movement(Actor to_blame = null);
        public void trigger_movement_effects(EMovementType mvflags = EMovementType.MV_DEFAULT,
                                      Actor to_blame = null)
        {
            move_needs_finalisation = true;
            last_move_pos = pos();
            last_move_flags = mvflags;
            finalise_movement(to_blame);
        }
        public void clear_deferred_move()
        {
            move_needs_finalisation = false;
            last_move_pos = default;
            last_move_flags = EMovementType.MV_DEFAULT;
        }

        public virtual void set_position(in Vector2Int c)
        {
            Vector2Int oldpos = position;
            position = c;
            Los.los_actor_moved(this, oldpos);
            Areas.areas_actor_moved(this, oldpos);
        }
        public Vector2Int pos() { return position; }

        public virtual void self_destruct() { }

        // Blink the actor to the destination. c should be a
        // valid target, though the method returns false
        // if the blink fails.
        public abstract bool blink_to(in Vector2Int c, bool quiet = false);

        public abstract bool swimming();
        public abstract bool floundering();

        // Returns true if the actor is exceptionally well balanced.
        public abstract bool extra_balanced();

        public abstract int get_hit_dice();
        public abstract int get_experience_level();

        public abstract bool can_pass_through_feat(EDungeonFeatureType grid);
        virtual bool can_pass_through(int x, int y)
        {
            return can_pass_through_feat(Env.grid(x, y));
        }
        public virtual bool can_pass_through(in Vector2Int c)
        {
            return can_pass_through_feat(Env.grid(c.x, c.y));
        }
        public abstract bool can_burrow();

        public abstract bool is_habitable_feat(EDungeonFeatureType actual_grid);
        public virtual bool is_habitable(in Vector2Int pos)
        {
            return is_habitable_feat(Env.grid(pos.x, pos.y));
        }

        public abstract uint body_size(EPartSizeType psize = EPartSizeType.PSIZE_TORSO,
                                    bool is_base = false);

        public abstract ItemDef weapon(int which_attack = -1);
        public ItemDef primary_weapon()
        {
            return weapon(0);
        }
        public virtual ItemDef offhand_weapon() { return null; }
        public abstract RandomVar attack_delay(ItemDef projectile = null);
        public abstract RandomVar melee_attack_delay();
        public abstract int has_claws(bool allow_tran = true);
        public abstract ItemDef shield();
        public abstract ItemDef offhand_item();
        public abstract ItemDef body_armour();
        public abstract int wearing(EObjectClassType obj_type, int sub_type, bool count_plus = 0, bool check_attuned = false);
        public abstract int wearing_ego(EObjectClassType obj_type, int ego);
        public int wearing_jewellery(int sub_type)
        {
            return wearing(EObjectClassType.OBJ_JEWELLERY, sub_type,
                            jewellery_type_has_pluses(sub_type),
                            sub_type == EJewelleryType.AMU_REGENERATION || sub_type == EJewelleryType.AMU_MANA_REGENERATION);
        }
        public abstract int scan_artefacts(EArtefactPropType which_property, List<ItemDef> matches = null);
        public abstract bool unrand_equipped(int unrand_index, bool include_melded = false);

        public virtual EHandsReqdType hands_reqd(ItemDef item, bool is_base = false)
        {
            return basic_hands_reqd(item, body_size(EPartSizeType.PSIZE_TORSO, is_base));
        }

        public abstract string name(EDescriptionLevelType type,
                            bool force_visible = false,
                            bool force_article = false);
        public abstract string pronoun(EPronounType which_pronoun,
                               bool force_visible = false);
        public abstract string conj_verb(string verb);
        public abstract string hand_name(bool plural, out bool can_plural);
        public abstract string foot_name(bool plural, out bool can_plural);
        public abstract string arm_name(bool plural, out bool can_plural);

        public abstract bool fumbles_attack();

        public abstract void attacking(Actor other);
        public abstract bool can_go_berserk();
        public abstract bool go_berserk(bool intentional, bool potion = false);
        public abstract bool berserk();
        public abstract bool can_see_invisible();
        public abstract bool invisible();
        public abstract bool nightvision();
        public abstract int reach_range(bool include_weapon = true);

        // Would looker be able to see the actor when in LOS?
        public abstract bool visible_to(Actor looker);

        // Is the given cell within LOS of the actor?
        public virtual bool see_cell(in Vector2Int p)
        {
            if (!Coord.in_bounds(pos()))
                return false;
            return cell_see_cell(pos(), p, LosType.LOS_DEFAULT);
        }
        public virtual bool see_cell_no_trans(in Vector2Int c)
        {
            return cell_see_cell(pos(), c, LosType.LOS_NO_TRANS);
        }

        // Can the actor actually see the target?
        public virtual bool can_see(Actor target)
        {
            return target.visible_to(this) && see_cell(target.pos());
        }

        // Visibility as required by messaging. In usual play:
        //   Does the player know what's happening to the actor?
        public bool observable()
        {
            return CrawlState.game_is_arena() || is_player() || Player.you.can_see(this);
        }

        public abstract bool is_icy();
        public abstract bool is_fiery();
        public abstract bool is_skeletal();
        public abstract bool can_mutate();
        public abstract bool can_safely_mutate(bool temp = true);
        public abstract bool can_polymorph();
        public abstract bool has_blood(bool temp = true);
        public abstract bool has_bones(bool temp = true);
        public abstract bool is_stationary();
        public abstract bool malmutate(Actor source, string reason = "");
        public abstract bool polymorph(int dur);
        public abstract bool doom(int amount);
        public abstract bool drain(Actor agent, bool quiet = false, int pow = 3);
        public abstract int hurt(Actor attacker, int amount,
                          EBeamType flavour = EBeamType.BEAM_MISSILE,
                      EKillMethodType kill_type = EKillMethodType.KILLED_BY_MONSTER,
                      string source = "",
                      string aux = "",
                      bool cleanup_dead = true,
                      bool attacker_effects = true);
        public abstract bool heal(int amount);
        public abstract void banish(Actor agent, string who = "", bool force = false);
        public abstract void blink(bool ignore_stasis = false);
        public abstract void teleport(bool right_now = false, bool wizard_tele = false);
        public abstract bool poison(Actor attacker, int amount = 1, bool force = false);
        public abstract bool sicken(int amount);
        public abstract void paralyse(Actor attacker, int strength, string source = "");
        public abstract void petrify(Actor attacker, bool force = false);
        public abstract bool fully_petrify(bool quiet = false);
        public abstract bool vex(Actor who, int dur, string source = "", string special_msg = "");
        public abstract void slow_down(Actor attacker, int strength);
        public abstract void confuse(Actor attacker, int strength);
        public abstract void put_to_sleep(Actor attacker, int duration, bool hibernate = false);
        public abstract void weaken(Actor attacker, int pow);
        public abstract void diminish(Actor attacker, int pow);
        public abstract bool strip_willpower(Actor attacker, int dur, bool quiet = false);
        public abstract bool drain_magic(Actor attacker, int pow);
        public abstract void daze(int duration);
        public abstract void vitrify(Actor attacker, int duration, bool quiet = false);
        public abstract bool floodify(Actor attacker, int duration, string substance = "water");
        public abstract void expose_to_element(EBeamType element, int strength = 0, Actor source = null, bool slow_cold_blood = true);
        public abstract void splash_with_acid(Actor evildoer);
        public abstract bool corrode(Actor source = null, string corrosion_msg = "the acid", int amount = 4);
        public virtual bool resists_dislodge(string @event = "") { return false; }

        public virtual bool can_hibernate(bool holi_only = false, bool intrinsic_only = false)
        {
            // Undead, nonliving, and plants don't sleep. If the monster is
            // berserk or already asleep, it doesn't sleep either.
            if (!can_sleep(holi_only))
                return false;

            if (!holi_only)
            {
                // The monster is cold-resistant and can't be hibernated.
                if (intrinsic_only && is_monster()
                        ? get_mons_resist(as_monster(), MR_RES_COLD) > 0
                        : res_cold() > 0)
                {
                    return false;
                }

                // The monster has slept recently.
                if (is_monster() && !intrinsic_only
                    && as_monster().has_ench(ENCH_SLEEP_WARY))
                {
                    return false;
                }
            }

            return true;
        }
        public virtual bool can_sleep(bool holi_only = false)
        {
            EMonHolyType holi = holiness();
            if ((holi & (EMonHolyType.MH_UNDEAD | EMonHolyType.MH_NONLIVING | EMonHolyType.MH_PLANT)) != 0)
                return false;

            if (!holi_only)
                return !(berserk() || clarity() || asleep());

            return true;
        }
        public abstract int beam_resists(Bolt beam, int hurted, bool doEffects, string source = "");
        public abstract bool can_feel_fear(bool include_unknown);

        public abstract int skill(ESkillType sk, int scale = 1, bool real = false, bool temp = true);
        public int skill_rdiv(ESkillType sk, int mult = 1, int div = 1)
        {
            return Rng.div_rand_round(skill(sk, mult * 256), div * 256);
        }

        public abstract int heads();

        public abstract int stat_hp();
        public abstract int stat_maxhp();

        public abstract int stealth();

        public abstract bool can_throw_large_rocks();

        public abstract int armour_class();
        public abstract int gdr_perc(bool random = true);
        public int apply_ac(int damage, int max_damage = 0,
                     AcType ac_rule = AcType.normal,
                     bool for_real = true)
        {
            int ac = Mathf.Max(armour_class(), 0);
            int gdr = gdr_perc();
            int saved = 0;
            switch (ac_rule)
            {
                case AcType.none:
                    return damage;
                case AcType.proportional:
                    saved = damage - apply_chunked_AC(damage, ac);
                    return Mathf.Max(damage - saved, 0);
                case AcType.normal:
                    saved = Rng.random2(1 + ac);
                    break;
                case AcType.half:
                    saved = Rng.random2(1 + ac) / 2;
                    ac /= 2;
                    break;
                case AcType.triple:
                    saved = Rng.random2(1 + ac);
                    saved += Rng.random2(1 + ac);
                    saved += Rng.random2(1 + ac);
                    ac *= 3;
                    break;
                default:
                    //die("invalid AC rule");
                    break;
            }

            // We only support GDR for normal melee attacks at the moment.
            // EVIL HACK: other callers of this function always pass 0 for max_damage,
            // hence disabling GDR. This is very silly! We should do this better!
            if (ac_rule == AcType.normal)
                saved = Mathf.Max(saved, Mathf.Min(gdr * max_damage / 100, Rng.div_rand_round(ac, 2)));
            if (for_real && (damage > 0) && is_player())
            {
                ItemDef armour = body_armour();
                if (armour!=null)
                    count_action(CactionType. CACT_ARMOUR, armour.sub_type);
                else
                    count_action(CactionType.CACT_ARMOUR, -1); // unarmoured subtype
            }

            return Mathf.Max(damage - saved, 0);
        }
        public abstract int evasion(bool ignore_temporary = false, Actor attacker = null);
        public abstract bool shielded();
        public virtual int shield_block_limit()
        {
            var sh = shield();
            if (!sh)
                return 1;
            return ItemSys.shield_block_limit(sh);
        }
        public bool shield_exhausted()
        {
            return shield_blocks >= shield_block_limit();
        }
        public abstract int shield_bonus();
        public abstract int shield_bypass_ability(int tohit);
        public virtual void shield_block_succeeded(Actor attacker)
        {
            var sh = shield();
            UnrandartEntry unrand_entry;

            if (sh != null
                && sh.base_type == EObjectClassType.OBJ_ARMOUR
                && get_armour_slot(sh) == SLOT_OFFHAND
                && is_artefact(sh)
                && is_unrandom_artefact(sh)
                && (unrand_entry = get_unrand_entry(sh.unrand_idx))
                && unrand_entry.melee_effects)
            {
                unrand_entry.melee_effects(sh, this, attacker, false, 0);
            }
        }
        public abstract int missile_repulsion();

        public abstract EMonsterType mons_species(bool zombie_base = false);

        public abstract EMonHolyType holiness(bool temp = true, bool incl_form = true);
        public abstract bool undead_or_demonic(bool temp = true);
        public virtual bool holy_wrath_susceptible()
        {
            return res_holy_energy() < 0;
        }
        public abstract bool is_holy();
        public abstract bool is_nonliving(bool temp = true, bool incl_form = true);
        public virtual bool evil()
        {
            return (holiness() & (EMonHolyType.MH_UNDEAD | EMonHolyType.MH_DEMONIC)) == 0;
        }
        public abstract int how_chaotic(bool check_spells_god = false);
        public abstract bool is_unbreathing();
        public abstract bool is_insubstantial();
        public abstract bool is_amorphous();
        public abstract int res_corr();
        public abstract bool res_damnation();
        public abstract int res_fire();
        public abstract int res_steam();
        public abstract int res_cold();
        public abstract int res_elec();
        public abstract int res_poison(bool temp = true);
        public abstract bool res_miasma(bool temp = true);
        public abstract bool res_water_drowning();
        public abstract bool res_sticky_flame();
        public abstract int res_holy_energy();
        public abstract int res_foul_flame();
        public abstract int res_negative_energy(bool intrinsic_only = false);
        public abstract bool res_torment();
        public abstract bool res_polar_vortex();
        public abstract bool res_petrify(bool temp = true);
        public abstract bool res_constrict();
        public abstract int res_blind();
        public int get_res(int res)
        {
            switch ((EMonResistFlags)res)
            {
                case EMonResistFlags.MR_RES_ELEC: return res_elec();
                case EMonResistFlags.MR_RES_POISON: return res_poison();
                case EMonResistFlags.MR_RES_FIRE: return res_fire();
                case EMonResistFlags.MR_RES_COLD: return res_cold();
                case EMonResistFlags.MR_RES_NEG: return res_negative_energy();
                case EMonResistFlags.MR_RES_MIASMA: return res_miasma();
                case EMonResistFlags.MR_RES_CORR: return res_corr();
                case EMonResistFlags.MR_RES_TORMENT: return res_torment();
                case EMonResistFlags.MR_RES_PETRIFY: return res_petrify();
                case EMonResistFlags.MR_RES_DAMNATION: return res_damnation();
                case EMonResistFlags.MR_RES_STEAM: return res_steam();
                default:
                    Debug.Assert(false);
                    return -1;
            }
        }
        public abstract int willpower();
        public virtual int check_willpower(Actor source, int power)
        {
            int wl = willpower();

            if (wl == WILL_INVULN)
                return 100;

            if (source)
                wl = apply_willpower_bypass(source, wl);

            // Marionettes get better hex success against friends to avoid hex casts
            // often being wasted with normal monster spellpower.
            if (source && source.is_monster()
                && source.as_monster().attitude == EMonAttitudeType.ATT_MARIONETTE
                && mons_atts_aligned(source.real_attitude(), temp_attitude()))
            {
                wl /= 2;
            }

            int adj_pow = ench_power_stepdown(power);

            int wlchance = (100 + wl) - adj_pow;
            int wlch2 = Rng.random2(100);
            wlch2 += Rng.random2(101);

            dprf("Power: %d (%d pre-stepdown), WL: %d, target: %d, roll: %d",
                 adj_pow, power, wl, wlchance, wlch2);

            return wlchance - wlch2;
        }
        public abstract bool no_tele(bool blink = false, bool temp = true);
        public virtual int inaccuracy()
        {
            return unrand_equipped(EUnrandType.UNRAND_AIR).toint();
        }
        public int inaccuracy_penalty()
        {
            return inaccuracy() * 5;
        }
        public abstract int slaying(bool throwing = false, bool random = true);
        public abstract bool antimagic_susceptible();

        public bool has_notele_item(List<ItemDef> matches = null)
        {
            return scan_artefacts(EArtefactPropType.ARTP_PREVENT_TELEPORTATION, matches).tobool();
        }
        public abstract bool stasis();
        public virtual bool cloud_immune(bool items = true)
        {
            return items && unrand_equipped((int)EUnrandType.UNRAND_RCLOUDS);
        }
        public virtual int angry(bool items = true)
        {
            int anger = 0;

            if (!items)
                return anger;

            return anger + 20 * wearing_ego(EObjectClassType.OBJ_ARMOUR,(int) ESpecialArmourType.SPARM_RAGE)
                         + scan_artefacts(EArtefactPropType.ARTP_ANGRY);
        }
        public virtual bool clarity(bool items = true)
        {
            return items && scan_artefacts(EArtefactPropType.ARTP_CLARITY).tobool();
        }
        public virtual bool faith(bool items = true)
        {
            return items && wearing_jewellery((int)EJewelleryType.AMU_FAITH).tobool();
        }
        public virtual int archmagi(bool items = true)
        {
            return items ? wearing_ego(EObjectClassType.OBJ_ARMOUR,(int) ESpecialArmourType.SPARM_ARCHMAGI)
                  + scan_artefacts(EArtefactPropType.ARTP_ARCHMAGI) : 0;
        }
        public virtual bool no_cast(bool items = true)
        {
            return items && scan_artefacts(EArtefactPropType.ARTP_PREVENT_SPELLCASTING).tobool();
        }
        public virtual bool reflection(bool items = true)
        {
            var j = wearing_jewellery((int)EJewelleryType.AMU_REFLECTION);
            var e = wearing_ego(EObjectClassType.OBJ_ARMOUR, (int)ESpecialArmourType.SPARM_REFLECTION);
            return items && (j.tobool() || e.tobool());
          
        }
        public virtual int extra_harm(bool items = true)
        {
            if (!items)
                return 0;

            int harm = wearing_ego(EObjectClassType.OBJ_ARMOUR, (int)ESpecialArmourType.SPARM_HARM) + scan_artefacts(EArtefactPropType.ARTP_HARM);

            return harm > 2 ? 2 : harm;
        }
        public abstract bool sunder_is_ready();

        public virtual bool rmut_from_item()
        {
            return scan_artefacts(EArtefactPropType.ARTP_RMUT) == 0;
        }
        public virtual bool evokable_invis()
        {
            var w = wearing_ego(EObjectClassType.OBJ_ARMOUR, (int)ESpecialArmourType.SPARM_INVISIBILITY);
            var a = scan_artefacts(EArtefactPropType.ARTP_INVISIBLE);
            return (w | a) == 0;
        }

        // Return an int so we know whether an item is the sole source.
        public virtual int equip_flight()
        {
            // For the player, this is cached on ATTR_PERM_FLIGHT
            return wearing_jewellery((int)EJewelleryType.RING_FLIGHT)
                   + wearing_ego(EObjectClassType.OBJ_ARMOUR, (int)ESpecialArmourType.SPARM_FLYING)
                   + scan_artefacts(EArtefactPropType.ARTP_FLY);
        }
        public virtual int spirit_shield(bool items = true)
        {
            int ss = 0;

            if (items)
            {
                ss += wearing_ego(EObjectClassType.OBJ_ARMOUR, (int)ESpecialArmourType.SPARM_SPIRIT_SHIELD);
                ss += wearing_jewellery((int)EJewelleryType.AMU_GUARDIAN_SPIRIT);
            }

            if (is_player())
                ss += Player.you.get_mutation_level(EMutationType.MUT_MANA_SHIELD);

            return ss;
        }
        public virtual int rampaging()
        {
            return wearing_ego(EObjectClassType.OBJ_ARMOUR, (int)ESpecialArmourType.SPARM_RAMPAGING)
           + scan_artefacts(EArtefactPropType.ARTP_RAMPAGING);
        }

        public abstract bool is_banished();
        public abstract bool is_web_immune();
        public abstract bool is_binding_sigil_immune();
        public abstract bool airborne();

        public virtual bool is_dragonkind()
        {
            return mons_class_is_draconic(mons_species());
        }
        public virtual int dragon_level()
        {
            if (!is_dragonkind())
                return 0;
            return Mathf.Min(get_experience_level(), 18);
        }

        public abstract bool paralysed();
        public abstract bool cannot_move();
        public abstract bool cannot_act();
        public abstract bool helpless();
        public abstract bool confused();
        public virtual bool asleep() { return false; }
        public abstract bool is_silenced();

        public abstract bool caught();
        public ECaughtType caught_by()
        {
            if (!caught())
                return ECaughtType.CAUGHT_NONE;

            if (props.exists(G.NET_IS_REAL_KEY))
            {
                if (props[G.NET_IS_REAL_KEY].get_bool())
                    return ECaughtType.CAUGHT_NET;
                else
                    return ECaughtType.CAUGHT_NET_NODROP;
            }

            return ECaughtType.CAUGHT_WEB;
        }
        public abstract void struggle_against_net();
        public abstract bool trap_in_web();
        public abstract bool trap_in_net(bool real, bool quiet = false);
        public abstract void stop_being_caught(bool drop_net = false);

        // self_halo: include own halo (actually if self_halo = false
        //            and has a halo, returns false; so if you have a
        //            halo you're not affected by others' halos for this
        //            purpose)
        public abstract bool backlit(bool self_halo = true, bool temp = true);
        public abstract bool umbra();
        // Within any actor's halo?
        virtual bool haloed()
        {
            return Areas.haloed(pos());
        }
        // Within an umbra?
        virtual bool umbraed()
        {
            return Areas.umbraed(pos());
        }
        // Halo radius.
        public abstract int halo_radius();
        // Silence radius.
        public abstract int silence_radius();
        // Demonspawn silence radius
        public abstract int demon_silence_radius();
        // Liquefying radius.
        public abstract int liquefying_radius();
        public abstract int umbra_radius();

        public abstract bool petrifying();
        public abstract bool petrified();

        public abstract bool liquefied_ground();

        public virtual bool handle_trap()
        {
            var trap = Traps.trap_at(pos());
            if (trap != null)
                trap.trigger(this);
            return trap != null;
        }

        public virtual void god_conduct(EConductType thing_done, int level) { }

        public virtual bool incapacitated()
        {
            return cannot_act()
                || asleep()
                || confused()
                || caught();
        }

        public abstract bool wont_attack();
        public abstract EMonAttitudeType temp_attitude();
        public abstract EMonAttitudeType real_attitude();

        public abstract bool has_spell(ESpellType spell);

        public virtual bool will_trigger_shaft()
        {
            return is_valid_shaft_level()
           // let's pretend that they always make their saving roll
           && !(is_monster()
                && (mons_is_elven_twin(this as Monster)
                    || as_monster().ype == EMonsterType.MONS_ORC_APOSTLE));
        }
        public virtual LevelId shaft_dest()
        {
            return generic_shaft_dest(LevelId.current());
        }
        public abstract bool do_shaft();

        public Vector2Int position;

        public Dictionary<string, CrawlStoreValue> props;

        public int shield_blocks;                 // Count of shield blocks this round.
        public bool triggered_spectral;           // Triggered spectral weapon this round

        // Constriction stuff:

        public uint constricted_by;
        public EConstrictType constricted_type;
        public int escape_attempts;

        // mids of all actors we are constricting.
        // Freed and set to nullptr when empty.
        public List<uint> constricting; // mid

        // Volatile state related to movement finalisation (should not be serialised)
        public bool move_needs_finalisation;
        public Vector2Int last_move_pos;
        public EMovementType last_move_flags;

        public void start_constricting(Actor whom, EConstrictType ctype, int duration = 0)
        {
            if (constricting == null)
                constricting = new List<uint>();

            Debug.Assert(!is_constricting(whom));
            Debug.Assert(!whom.is_constricted());

            constricting.Add(whom.mid);
            whom.constricted_by = mid;
            whom.constricted_type = ctype;

            if (whom.is_player())
                Player.you.redraw_evasion = true;

            if (duration > 0)
            {
                if (whom.is_player())
                    Player.you.duration[EDurationType.DUR_CONSTRICTED] = duration * G.BASELINE_DELAY;
                else
                    whom.as_monster().add_ench(new MonEnchant(EEnchantType.ENCH_CONSTRICTED, this, duration * Defines.BASELINE_DELAY));
            }
        }

        public void stop_constricting(uint/*mid_t*/ whom, bool intentional = false, bool quiet = false, string escape_verb = "")
        {
            if (constricting == null)
                return;

            for (int i = constricting.Count - 1; i >= 0; --i)
            {
                if (constricting[i] == whom)
                {
                    end_constriction(whom, intentional, quiet, escape_verb);
                    constricting.RemoveAt(i);

            if (constricting._IsEmpty())
                    {
                        constricting = null;
                    }

                    return;
                }
            }
        }
        void stop_constricting_all(bool intentional = false, bool quiet = false)
        {
            if (constricting==null)
                return;

            foreach (var entry in constricting)
                end_constriction(entry, intentional, quiet);


            constricting = null;
        }

        static bool _invalid_constricting_map_entry(Actor constrictee)
        {
            return !constrictee
                || !constrictee->alive()
                || !constrictee->is_constricted();
        }
        public void stop_directly_constricting_all(bool entangling_only = false)
        {
            if (constricting == null)
                return;

            for (int i = constricting.Count - 1; i >= 0; --i)
            {
                Actor constrictee = actor_by_mid(constricting[i]);
                if (_invalid_constricting_map_entry(constrictee)
                    || ((!entangling_only && constrictee.constricted_type == EConstrictType.CONSTRICT_MELEE)
                        || constrictee.constricted_type == EConstrictType. CONSTRICT_ENTANGLE))
                {
                    end_constriction(constricting[i], false, false);
                    constricting.RemoveAt(i);
                }
            }

            if (constricting._IsEmpty())
            {
                constricting = null;
            }
        }
        public void stop_being_constricted(bool quiet = false, string escape_verb = "")
        {
            var constrictor = actor_by_mid(constricted_by);

            if (constrictor)
                constrictor.stop_constricting(mid, false, quiet, escape_verb);

            // In case the actor no longer exists.
            clear_constricted();
        }

        public abstract bool attempt_escape();

        public bool can_constrict(Actor defender, EConstrictType typ)
        {
            if (defender.is_constricted() || defender.res_constrict())
                return false;

            if (typ == EConstrictType.CONSTRICT_MELEE)
            {
                return can_see(defender)
                        && !confused()
                        && body_size(EPartSizeType.PSIZE_BODY) >= defender.body_size(EPartSizeType.PSIZE_BODY)
                        && grid_distance(pos(), defender.pos()) <= reach_range(false)
                        && (!num_constricting(EConstrictType.CONSTRICT_MELEE) || has_usable_tentacle());
            }
            else if (typ == EConstrictType.CONSTRICT_ENTANGLE)
            {
                return grid_distance(pos(), defender.pos()) <= reach_range()
                        && !num_constricting(CONSTRICT_ENTANGLE);
            }

            if (!see_cell_no_trans(defender.pos()))
                return false;

            return feat_has_solid_floor(G.env.grid(defender.pos()));
        }
        public bool has_invalid_constrictor(bool move = false)
        {
            if (!is_constricted())
                return false;

            var attacker = actor_by_mid(constricted_by, true);
            if (!attacker || !attacker.alive())
                return true;

            // Direct constriction (e.g. by nagas and octopode players or AT_CONSTRICT)
            // must happen with aux range. Entangling brand constriction gets to add
            // the polearm range on top of that.
            if (constricted_type == EConstrictType.CONSTRICT_MELEE)
                return grid_distance(attacker.pos(), pos()) > attacker.reach_range(false);
            else if (constricted_type == EConstrictType.CONSTRICT_ENTANGLE)
                return grid_distance(attacker.pos(), pos()) > attacker.reach_range();

            // Indirect constriction requires the defender not to move.
            return move
                // Constriction doesn't work out of LOS, to avoid sauciness.
                || !attacker.see_cell(pos())
                || !feat_has_solid_floor(G.env.grid(pos()));
        }
        public void clear_invalid_constrictions(bool move = false)
        {
            if (has_invalid_constrictor(move))
                stop_being_constricted();

            if (constricting._IsEmpty())
                return;

            Vector2Int last_pos = last_move_pos.origin() ? pos() : last_move_pos;
            for (int i = constricting.Count - 1; i >= 0; --i)
            {
                var constrictee = actor_by_mid(constricting[i]);
                if (_invalid_constricting_map_entry(constrictee)
                    || constrictee.has_invalid_constrictor()
                    // Break melee constriction that is still otherwise valid if we
                    // moved further away from our target than we previously were.
                    || ((constrictee.constricted_type == EConstrictType. CONSTRICT_MELEE
                         || constrictee.constricted_type == EConstrictType.CONSTRICT_ENTANGLE)
                        && grid_distance(last_pos, constrictee.pos())
                           < grid_distance(pos(), constrictee.pos()))
                    )
                {
                    stop_constricting(constricting[i], false, false);
                }
            }
        }
        public void handle_constriction()
        {
            if (is_sanctuary(pos()))
                stop_constricting_all(true);

            // Constriction should have stopped the moment the actors became
            // non-adjacent; but disabling constriction by hand in every single place
            // is too error-prone.
            clear_invalid_constrictions();

            if (constricting!=null)
                return;

            // need to make a copy, since constriction_damage_defender can
            // unpredictably invalidate constricting
            var tmp_constricting = constricting;
            foreach (var i in tmp_constricting)
            {
                var defender = actor_by_mid(i);
                if (defender && defender.alive())
                    constriction_damage_defender(defender);
            }

            clear_invalid_constrictions();
        }
        public bool is_constricted()
        {
            return constricted_by!=0;
        }
        public bool is_constricting()
        {
            return constricting!=null && constricting._NotEmpty();
        }
        public bool is_constricting(Actor victim)
        {
            return is_constricting()
          && constricting.Contains(victim.mid);
        }
        public int num_constricting(EConstrictType ctype = EConstrictType.CONSTRICT_MELEE)
        {
            if (constricting == null)
                return 0;

            int count = 0;
            foreach (var entry in constricting)
            {
                var constrictee = actor_by_mid(entry);
                if (constrictee && constrictee.constricted_type == ctype)
                    ++count;
            }

            return count;
        }
        public abstract bool has_usable_tentacle();
        public abstract int constriction_damage(EConstrictType typ);

        // Be careful using this, as it doesn't keep the constrictor in sync.
        public virtual void clear_constricted()
        {
            constricted_by = 0;
            constricted_type = EConstrictType.CONSTRICT_NONE;
            escape_attempts = 0;
        }

        public virtual string describe_props() { return ""; }

        public virtual string resist_margin_phrase(int margin) { return ""; }

        public void collide(in Vector2Int newpos, Actor agent, int damage)
        {
            Actor other = actor_at(newpos);

            bool immune = !could_harm(agent, this);
            bool immune_other = other ? !could_harm(agent, other)
                                           : false;

            Debug.Assert(this != other);
            Debug.Assert(alive());

            if (mons_is_projectile(type)
                || other && mons_is_projectile(other->type))
            {
                return;
            }

            if (is_monster() && !immune)
                behaviour_event(as_monster(), ME_WHACK, agent);

            int dam = apply_ac(damage);

            if (other && other->alive())
            {
                int damother = other.apply_ac(damage);
                if (Player.you.can_see(this) || Player.you.can_see(*other))
                {
                    mprf("%s %s with %s%s",
                         name(EDescriptionLevelType.DESC_THE),
                         conj_verb("collide"),
                         other.name(EDescriptionLevelType.DESC_THE),
                         attack_strength_punctuation((dam + damother) / 2));
                    // OK, now do the messaging for protected monsters.
                    if (immune)
                        could_harm(agent, this, true, true);
                    if (immune_other)
                        could_harm(agent, other, true, true);
                }

                if (other.is_monster() && !immune_other)
                    behaviour_event(other.as_monster(), ME_WHACK, agent);

                string thisname = name(EDescriptionLevelType.DESC_A, true);
                string othername = other.name(EDescriptionLevelType.DESC_A, true);
                if (other.alive() && !immune_other)
                {
                    other.hurt(agent, damother, EBeamType.BEAM_MISSILE,EKillMethodType.KILLED_BY_COLLISION,
                                othername, thisname);
                    if (damother.tobool() && other.is_monster())
                        print_wounds(other.as_monster());
                }
                if (alive() && !immune)
                {
                    hurt(agent, dam, EBeamType.BEAM_MISSILE, EKillMethodType. KILLED_BY_COLLISION,
                         thisname, othername);
                    if (dam && is_monster())
                        print_wounds(as_monster());
                }
                return;
            }

            if (you.can_see(this))
            {
                if (!can_pass_through_feat(G.env.grid(newpos)))
                {
                    mprf("%s %s into %s%s",
                         name(EDescriptionLevelType.DESC_THE), conj_verb("slam"),
                         env.map_knowledge(newpos).known()
                         ? feature_description_at(newpos, false, DESC_THE)
                               
                         : "something",
                         attack_strength_punctuation(dam));
                }
                else
                {
                    mprf("%s violently %s moving%s",
                         name(EDescriptionLevelType.DESC_THE), conj_verb("stop"),
                         attack_strength_punctuation(dam));
                }

                if (immune)
                    could_harm(agent, this, true, true); // messaging
            }

            if (!immune)
            {
                hurt(agent, dam, BEAM_MISSILE, KILLED_BY_COLLISION,
                     "", feature_description_at(newpos));
                if (dam && is_monster())
                    print_wounds(as_monster());
            }
        }
        public bool knockback(Actor cause, int dist, int pow, string source_name)
        {
            if (is_stationary() || resists_dislodge("being knocked back"))
                return false;

            Vector2Int source = cause.pos();
            Vector2Int oldpos = pos();

            if (source == oldpos)
                return false;

            RayDef ray = new RayDef();
            Los.fallback_ray(source, oldpos, ray);
            while (ray.pos() != oldpos)
                ray.advance();

            Vector2Int newpos = oldpos;
            for (int dist_travelled = 0; dist_travelled < dist; ++dist_travelled)
            {
                RayDef oldray = ray;

                ray.advance();

                newpos = ray.pos();
                if (newpos == oldray.pos() || actor_at(newpos)
                    || !in_bounds(newpos) || !is_habitable(newpos))
                {
                    ray = oldray;
                    break;
                }

                move_to(newpos, MV_DEFAULT, true);
            }

            if (newpos == oldpos)
                return false;

            if (you.can_see(*this))
            {
                mprf("%s %s knocked back%s%s.",
                     name(EDescriptionLevelType.DESC_THE),
                     conj_verb("are"),
                     !source_name.empty() ? " by the " : "",
                     source_name);
            }

            if (dmg > 0 && pos() != newpos)
                collide(newpos, &cause, dmg);

            // Stun the monster briefly so that it doesn't look as though it wasn't
            // knocked back at all
            if (is_monster())
                as_monster().speed_increment -= Rng.random2(6) + 4;

            finalise_movement();

            return true;
        }
        public Vector2Int stumble_pos(Vector2Int targ)
        {
            if (is_stationary() || resists_dislodge("") || targ == pos())
                return Vector2Int();

            Vector2Int oldpos = pos();
            ray_def ray;
            fallback_ray(oldpos, targ, ray);
            if (!ray.advance()) // !?
                return Vector2Int();

            Vector2Int back_dir = oldpos - ray.pos();
            Vector2Int newpos = oldpos + back_dir;
            if (!adjacent(newpos, oldpos)) // !?
                return Vector2Int();

            if (!in_bounds(newpos) || !is_habitable(newpos))
                return Vector2Int();

            Actor other = actor_at(newpos);
            if (other && can_see(other))
                return Vector2Int();

            return newpos;
        }
        public bool stumble_away_from(Vector2Int targ, string src = "")
        {
            Vector2Int newpos = stumble_pos(targ);

            if (newpos.origin()
                || actor_at(newpos)
                || resists_dislodge("being knocked back"))
            {
                return false;
            }

            if (is_player() && !src.empty())
                mprf("%s sends you backwards.", uppercase_first(src));
            else if (you.can_see(*this) && !src.empty())
                mprf("%s is knocked back by %s.", name(EDescriptionLevelType.DESC_THE), src);

            move_to(newpos);

            return true;
        }

        public static Actor ensure_valid_actor(Actor act)
        {
            if (!act)
                return null;
            if (act.is_player())
                return act;
            var mon = act.as_monster();
            if (mon.mid == mid_t.MID_YOU_FAULTLESS)
                return G.you;
            if (invalid_monster(mon))
                return null;
            return mon;
        }

        private void constriction_damage_defender(Actor defender)
        {
            const auto typ = defender.constricted_type;
            int damage = constriction_damage(typ);
            int basedam = damage;
            damage = defender.apply_ac(damage, 0, AcType::half);
            int acdam = damage;
            damage = timescale_damage(this, damage);
            int timescale_dam = damage;

            string exclamations;
            if (damage <= 0 && is_player()
                && you.can_see(defender))
            {
                exclamations = ", but do no damage.";
            }
            else
                exclamations = attack_strength_punctuation(damage);

            if (is_player() || you.can_see(*this))
            {
                string attacker_desc;
                bool force_plural = true;
                switch (typ)
                {
                    case EConstrictType.CONSTRICT_BVC:
                        attacker_desc = "The zombie hands";
                        break;
                    case EConstrictType.CONSTRICT_ROOTS:
                        attacker_desc = "The grasping roots";
                        break;
                    case EConstrictType.CONSTRICT_ENTANGLE:
                        attacker_desc = "The vines";
                        break;
                    default:
                        force_plural = false;
                        if (is_player())
                            attacker_desc = "You";
                        else
                            attacker_desc = name(EDescriptionLevelType.DESC_THE);
                        break;
                }

                mprf("%s %s %s%s%s", attacker_desc,
                     force_plural ? "constrict"
                                  : conj_verb("constrict"),
                     defender.name(EDescriptionLevelType.DESC_THE),

                     "",
                     exclamations);
            }
            else if (you.can_see(defender) || defender.is_player())
            {
                mprf("%s %s constricted%s%s",
                     defender.name(EDescriptionLevelType.DESC_THE),
                     defender.conj_verb("are"),

                     "",

                     exclamations);
            }

            damage = defender.hurt(this, damage, BEAM_MISSILE, KILLED_BY_CONSTRICTION, "",
                                   "", false);


            dprf("constrict at: %s df: %s base %d ac %d tsc %d inf %d",
                 name(DESC_PLAIN, true),
                 defender.name(DESC_PLAIN, true),
                 basedam, acdam, timescale_dam, infdam);

            if (defender.is_monster()
                && defender.type != MONS_NO_MONSTER // already dead and reset
                && defender.as_monster()->hit_points < 1)
            {
                monster_die(*defender.as_monster(), this);
            }
        }
        private void end_constriction(uint/*mid_t*/ whom, bool intentional, bool quiet, string escape_verb = "")
        {
            var constrictee = actor_by_mid(whom);

            if (!constrictee)
                return;

            var ctype = constrictee.constricted_type;
            constrictee.clear_constricted();

            if (!quiet && alive() && constrictee.alive()
                && (Player.you.see_cell(pos()) || Player.you.see_cell(constrictee.pos())))
            {
                string attacker_desc;
                string verb = intentional ? "release" : "lose";
                bool force_plural = true;

                if (ctype == EConstrictType.CONSTRICT_BVC)
                    attacker_desc = "The zombie hands";
                else if (ctype == EConstrictType.CONSTRICT_ROOTS)
                    attacker_desc = "The roots";
                else if (ctype == EConstrictType.CONSTRICT_ENTANGLE)
                    attacker_desc = "The vines";
                else
                {
                    force_plural = false;
                    attacker_desc = name(EDescriptionLevelType.DESC_THE);
                }

                // Print a different message when breaking free of constriction via
                // blinking or similar
                if (escape_verb._NotEmpty())
                {
                    mprf("%s %s free of %s!",
                         constrictee.name(EDescriptionLevelType.DESC_THE) , escape_verb ,
                         attacker_desc.ToLower());
                }
                else
                {
                    mprf("%s %s %s grip on %s.",
                        attacker_desc,
                        force_plural ? verb
                                    : conj_verb(verb),
                        force_plural ? "their" : pronoun(EPronounType.PRONOUN_POSSESSIVE),
                        constrictee.name(EDescriptionLevelType.DESC_THE));
                }
            }
        }
    }
}
