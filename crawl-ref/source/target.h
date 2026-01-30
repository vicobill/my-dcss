#pragma once

#include <vector>

#include "beam.h"
#include "coordit.h"
#include "los-type.h"

using std::vector;

struct passwall_path;

enum aff_type // sign and non-zeroness matters
{
    AFF_TRACER = -1,
    AFF_NO      = 0,
    AFF_MAYBE   = 1, // can possibly affect
    AFF_YES,         // intended/likely to affect
    // If you want to extend this to pass the probability somehow, feel free to,
    // just keep AFF_YES the minimal "bright" value.
    AFF_LANDING,     // Valid shadow step landing site
    AFF_MULTIPLE,    // Passes through multiple times
};

class Targeter;

// radius_iterator might be better, but the code is too incomprehensible
// to subclass
class targeting_iterator : public rectangle_iterator
{
public:
    targeting_iterator(Targeter &t, aff_type _threshold);
    void operator ++() override;
    aff_type is_affected();

private:
    Targeter &tgt;
    aff_type threshold;
};

class Targeter
{
public:
    Targeter() :  agent(nullptr), obeys_mesmerise(false) {};
    virtual ~Targeter() {};

    Vector2Int origin;
    Vector2Int aim;
    const Actor* agent;
    string why_not;
    bool obeys_mesmerise; // whether the rendering of ranges should take into account mesmerise effects

    virtual bool set_aim(Vector2Int a);
    virtual bool valid_aim(Vector2Int a) = 0;
    virtual bool preferred_aim(Vector2Int a);
    virtual bool can_affect_outside_range();
    virtual bool can_affect_walls();

    virtual aff_type is_affected(Vector2Int loc) = 0;
    virtual bool can_affect_unseen();
    virtual bool affects_monster(const MonsterInfo& mon);
    virtual bool harmful_to_player();

    targeting_iterator affected_iterator(aff_type threshold = AFF_YES);
protected:
    bool anyone_there(Vector2Int loc);
};

class TargeterBeam : public Targeter
{
public:
    TargeterBeam(const Actor *act, int range, zap_type zap, int pow,
                   int min_expl_rad, int max_expl_rad);
    Bolt beam;
    virtual bool set_aim(Vector2Int a) override;
    bool valid_aim(Vector2Int a) override;
    bool can_affect_outside_range() override;
    virtual aff_type is_affected(Vector2Int loc) override;
    virtual bool affects_monster(const MonsterInfo& mon) override;
    bool harmful_to_player() override;
protected:
    vector<Vector2Int> path_taken; // Path beam took.
    void set_explosion_aim(Bolt tempbeam);
    void set_explosion_target(Bolt &tempbeam);
    int min_expl_rad, max_expl_rad;
    int range;
private:
    bool penetrates_targets;
    ExplosionMap exp_map_min, exp_map_max;
};

class targeter_view : public Targeter
{
public:
    targeter_view();
    bool valid_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
};

class TargeterSmite : public Targeter
{
public:
    TargeterSmite(const Actor *act, int range = LOS_RADIUS,
                    int exp_min = 0, int exp_max = 0,
                    bool harmless_to_player = false,
                    bool wall_ok = false, bool monster_okay = true,
                    bool (*affects_pos_func)(const Vector2Int &) = 0);
    virtual bool set_aim(Vector2Int a) override;
    virtual bool valid_aim(Vector2Int a) override;
    virtual bool can_affect_outside_range() override;
    bool can_affect_walls() override;
    aff_type is_affected(Vector2Int loc) override;
    bool harmful_to_player() override;
protected:
    // assumes exp_map is valid only if >0, so let's keep it private
    int exp_range_min, exp_range_max;
    ExplosionMap exp_map_min, exp_map_max;
    int range;
private:
    bool cannot_harm_player;
    bool affects_walls;
    bool can_target_monsters;
    bool (*affects_pos)(const Vector2Int &);
};

class targeter_permafrost : public TargeterSmite
{
public:
    targeter_permafrost(const Actor &act);
    aff_type is_affected(Vector2Int loc) override;
private:
    set<Vector2Int> targets;
    set<Vector2Int> possible_centres;
    bool single_target;
};

class targeter_walljump : public TargeterSmite
{
public:
    targeter_walljump();
    aff_type is_affected(Vector2Int loc) override;
    bool valid_aim(Vector2Int a) override;
};

class targeter_transference : public TargeterSmite
{
public:
    targeter_transference(const Actor *act, int aoe);
    bool valid_aim(Vector2Int a) override;
    bool affects_monster(const MonsterInfo& mon) override;
};

class targeter_inner_flame : public TargeterSmite
{
public:
    targeter_inner_flame(const Actor *act, int range);
    bool valid_aim(Vector2Int a) override;
};

class targeter_simulacrum : public TargeterSmite
{
public:
    targeter_simulacrum(const Actor *act, int range);
    bool valid_aim(Vector2Int a) override;
};

class targeter_unravelling : public TargeterSmite
{
public:
    targeter_unravelling();
    bool valid_aim(Vector2Int a) override;
    bool set_aim(Vector2Int a) override;
};

class targeter_fragment : public TargeterSmite
{
public:
    targeter_fragment(const Actor *act, int power, int range = LOS_RADIUS);
    bool set_aim(Vector2Int a) override;
    bool valid_aim(Vector2Int a) override;
private:
    int pow;
};

class targeter_airstrike : public Targeter
{
public:
    targeter_airstrike();
    aff_type is_affected(Vector2Int loc) override;
    bool valid_aim(Vector2Int a) override;
    bool can_affect_outside_range() override { return false; };
    bool can_affect_walls() override { return false; };
    bool can_affect_unseen() override { return true; }; // show empty space outside LOS
};

class targeter_passage : public TargeterSmite
{
public:
    targeter_passage(int _range);
    aff_type is_affected(Vector2Int loc) override;
};

class targeter_reach : public Targeter
{
public:
    targeter_reach(const Actor* act, int ran = 1);
    int range;
    bool valid_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
};

class targeter_cleave : public Targeter
{
public:
    targeter_cleave(const Actor* act, Vector2Int target, int range);
    aff_type is_affected(Vector2Int loc) override;
    bool valid_aim(Vector2Int) override;
    bool set_aim(Vector2Int a) override;
private:
    set<Vector2Int> targets;
    int range;
};

class targeter_cloud : public Targeter
{
public:
    targeter_cloud(const Actor* act, ECloudType ctype, int range = LOS_RADIUS,
                   int count_min = 8, int count_max = 10);
    bool set_aim(Vector2Int a) override;
    bool valid_aim(Vector2Int a) override;
    bool can_affect_outside_range() override;
    aff_type is_affected(Vector2Int loc) override;
    bool harmful_to_player() override;
    ECloudType ctype;
    int range;
    int cnt_min, cnt_max;
    map<Vector2Int, aff_type> seen;
    vector<vector<Vector2Int> > queue;
};

class targeter_splash : public TargeterBeam
{
public:
    targeter_splash(const Actor *act, int ran, int pow);
    aff_type is_affected(Vector2Int loc) override;
};

class TargeterRadius : public Targeter
{
public:
    TargeterRadius(const Actor *act, los_type _los = LOS_DEFAULT,
                    int ran = LOS_RADIUS, int ran_max = 0, int ran_min = 0,
                    int ran_maybe = 0);
    bool valid_aim(Vector2Int a) override;
    virtual aff_type is_affected(Vector2Int loc) override;
private:
    los_type los;
    int range, range_max, range_min, range_maybe;
};

// like TargeterRadius, but converts all AFF_YESes to AFF_MAYBE
class targeter_maybe_radius : public TargeterRadius
{
public:
    targeter_maybe_radius(const Actor *act, los_type _los = LOS_DEFAULT,
                  int ran = LOS_RADIUS, int ran_max = 0, int ran_min = 0)
        : TargeterRadius(act, _los, ran, ran_max, ran_min)
    { }

    virtual aff_type is_affected(Vector2Int loc) override
    {
        if (TargeterRadius::is_affected(loc))
            return AFF_MAYBE;
        else
            return AFF_NO;
    }
};

class targeter_refrig : public TargeterRadius
{
public:
    targeter_refrig(Actor *act)
        : TargeterRadius(act, LOS_NO_TRANS, LOS_RADIUS, 0, 1)
    { }

    aff_type is_affected(Vector2Int loc) override;
};

class targeter_flame_wave : public TargeterRadius
{
public:
    targeter_flame_wave(int _range);
    aff_type is_affected(Vector2Int loc) override;
};

class targeter_siphon_essence : public TargeterRadius
{
public:
    targeter_siphon_essence();
    aff_type is_affected(Vector2Int loc) override;
};

class targeter_thunderbolt : public Targeter
{
public:
    targeter_thunderbolt(const Actor *act, int r, Vector2Int _prev);

    bool valid_aim(Vector2Int a) override;
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
    map<Vector2Int, aff_type> zapped;
    FixedVector<int, LOS_RADIUS + 1> arc_length;
private:
    Vector2Int prev;
    int range;
};

class targeter_cone : public Targeter
{
public:
    targeter_cone(const Actor *act, int r);

    bool valid_aim(Vector2Int a) override;
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
    map<Vector2Int, aff_type> zapped;
    FixedVector< map<Vector2Int, aff_type>, LOS_RADIUS + 1 > sweep;
private:
    int range;
};

#define CLOUD_CONE_BEAM_COUNT 11

class targeter_monster_sequence : public TargeterBeam
{
public:
    targeter_monster_sequence(const Actor *act, int pow, int range);
    bool set_aim(Vector2Int a);
    bool valid_aim(Vector2Int a);
    aff_type is_affected(Vector2Int loc);
private:
    ExplosionMap exp_map;
};

class targeter_passwall : public TargeterSmite
{
public:
    targeter_passwall(int max_range);
    bool set_aim(Vector2Int a) override;
    bool valid_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
    bool can_affect_outside_range() override;
    bool can_affect_unseen() override;
    bool affects_monster(const MonsterInfo& mon) override;

private:
    unique_ptr<passwall_path> cur_path;
};

class targeter_dig : public TargeterBeam
{
public:
    targeter_dig(int max_range);
    bool valid_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
    bool can_affect_unseen() override;
    bool can_affect_walls() override;
    bool affects_monster(const MonsterInfo& mon) override;
private:
    map<Vector2Int, int> aim_test_cache;
};

class targeter_overgrow: public Targeter
{
public:
    targeter_overgrow();
    bool can_affect_walls() override { return true; }
    bool valid_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
    bool set_aim(Vector2Int a) override;
    set<Vector2Int> affected_positions;
private:
    bool overgrow_affects_pos(const Vector2Int &p);
};

class targeter_charge : public Targeter
{
public:
    targeter_charge(const Actor *act, int range);
    bool valid_aim(Vector2Int a) override;
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
private:
    int range;
    vector<Vector2Int> path_taken; // Path the charge took.
};

// a fixed los Targeter matching how it is called for shatter, with a custom
// tweak to affect walls.
class targeter_shatter : public TargeterRadius
{
public:
    targeter_shatter(const Actor *act) : TargeterRadius(act, LOS_ARENA) { }
    bool can_affect_walls() override { return true; }
    aff_type is_affected(Vector2Int loc) override;
};

// A fixed Targeter for multi-position attacks, i.e. los stuff that
// affects various squares, or monsters non-locally. For los stuff that
// affects only monsters on a per-monster case basis see targeter_multimonster
class targeter_multiposition : public Targeter
{
public:
    targeter_multiposition(const Actor *a, vector<Vector2Int> seeds,
                           aff_type _positive=AFF_MAYBE);
    targeter_multiposition(const Actor *a, vector<Monster *> seeds,
                           aff_type _positive=AFF_MAYBE);
    targeter_multiposition(const Actor *a, initializer_list<Vector2Int> seeds,
                           aff_type _positive=AFF_MAYBE);

    void add_position(const Vector2Int &c, bool force=false);
    bool valid_aim(Vector2Int) override { return true; }
    bool can_affect_walls() override { return true; }
    aff_type is_affected(Vector2Int loc) override;

protected:
    set<Vector2Int> affected_positions;
    aff_type positive;
};

class targeter_scorch : public targeter_multiposition
{
public:
    targeter_scorch(const Actor &a, int _range, bool affect_invis);
    bool valid_aim(Vector2Int c) override;

protected:
    int range;
};

class targeter_chain_lightning : public Targeter
{
public:
    targeter_chain_lightning();
    bool valid_aim(Vector2Int) override { return true; }
    aff_type is_affected(Vector2Int loc) override;
private:
    set<Vector2Int> potential_victims;
    set<Vector2Int> closest_victims;
};

// A static Targeter for Maxwell's Coupling
// that finds the closest monster using the absolute zero code.
class targeter_maxwells_coupling : public targeter_multiposition
{
public:
    targeter_maxwells_coupling();
};

class targeter_multifireball : public targeter_multiposition
{
public:
    targeter_multifireball(const Actor *a, vector<Vector2Int> seeds);
};

// this is implemented a bit like multifireball, but with some tweaks
class targeter_walls : public targeter_multiposition
{
public:
    targeter_walls(const Actor *a, vector<Vector2Int> seeds);

    aff_type is_affected(Vector2Int loc) override;
    bool can_affect_walls() override { return true; }
};

// a class for fixed beams at some offset from the player
class targeter_starburst_beam : public TargeterBeam
{
public:
    targeter_starburst_beam(const Actor *a, int _range, int pow, const Vector2Int &offset);
    // this is a bit of ui hack: lets us set starburst beams even when the
    // endpoint would be out of los
    bool can_affect_unseen() override { return true; }
    bool valid_aim(Vector2Int) override { return true; }
};

class targeter_starburst : public Targeter
{
public:
    targeter_starburst(const Actor *a, int range, int pow);
    bool valid_aim(Vector2Int) override { return true; }
    aff_type is_affected(Vector2Int loc) override;
    vector<targeter_starburst_beam> beams;
};

// A Targeter for Eringya's Noxious Bog that finds cells that can be bogged.
class targeter_bog : public targeter_multiposition
{
public:
    targeter_bog(const Actor *a);
};

class targeter_ignite_poison : public targeter_multiposition
{
public:
    targeter_ignite_poison(Actor *a);
};

class targeter_multimonster : public Targeter
{
public:
    targeter_multimonster(const Actor *a);

    bool valid_aim(Vector2Int) override { return true; }
    aff_type is_affected(Vector2Int loc) override;
protected:
    bool check_monster;
};

class targeter_drain_life : public targeter_multimonster
{
public:
    targeter_drain_life();
    bool affects_monster(const MonsterInfo& mon) override;
};

class targeter_discord : public targeter_multimonster
{
public:
    targeter_discord();
    bool affects_monster(const MonsterInfo& mon) override;
};

class targeter_englaciate : public targeter_multimonster
{
public:
    targeter_englaciate();
    bool affects_monster(const MonsterInfo& mon) override;
};

class targeter_fear : public targeter_multimonster
{
public:
    targeter_fear();
    bool affects_monster(const MonsterInfo& mon) override;
};

class targeter_intoxicate : public targeter_multimonster
{
public:
    targeter_intoxicate();
    bool affects_monster(const MonsterInfo& mon) override;
};

class targeter_anguish : public targeter_multimonster
{
public:
    targeter_anguish();
    bool affects_monster(const MonsterInfo& mon) override;
};

class targeter_poisonous_vapours : public TargeterSmite
{
public:
    targeter_poisonous_vapours(const Actor *act, int range);
    bool affects_monster(const MonsterInfo& mon) override;
    bool valid_aim(Vector2Int a) override;
};

class targeter_boulder : public TargeterBeam
{
public:
    targeter_boulder(const Actor* caster, int boulder_hp);
    bool valid_aim(Vector2Int a) override;
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
private:
    int hp;
    map<Vector2Int, aff_type> boulder_sim;
};

class targeter_chain : public TargeterBeam
{
public:
    targeter_chain(const Actor *act, int r, zap_type ztype);
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;

private:
    set<Vector2Int> chain_targ;
};

class TargeterBindSoul : public TargeterSmite
{
public:
    TargeterBindSoul();
    bool valid_aim(Vector2Int a) override;
};

class targeter_explosive_beam : public TargeterBeam
{
public:
    targeter_explosive_beam(const Actor *act, zap_type ztype,
                            int pow, int range,
                            bool explode_on_monsters = true,
                            bool always_explode = false);
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
private:
    ExplosionMap exp_map;
    bool explode_on_monsters;
    bool always_explode;
};

class targeter_galvanic : public TargeterBeam
{
public:
    targeter_galvanic(const Actor *act, int pow, int range);
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
private:
    vector<Vector2Int> jolt_targets;
};

class targeter_gavotte : public TargeterBeam
{
public:
    targeter_gavotte(const Actor* caster);
    bool valid_aim(Vector2Int a) override;
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
    bool harmful_to_player() override { return false; };
private:
    vector<Vector2Int> affected_monsters;
};

class targeter_magnavolt : public TargeterSmite
{
public:
    targeter_magnavolt(const Actor *act, int range);
    bool valid_aim(Vector2Int a) override;
    bool preferred_aim(Vector2Int a) override;
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
private:
    vector<Vector2Int> beam_targets;
    vector<Vector2Int> beam_paths;
};

class targeter_mortar : public TargeterBeam
{
public:
    targeter_mortar(const Actor* act, int max_range);
    bool valid_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
    bool can_affect_unseen() override;
    bool can_affect_walls() override;
    bool affects_monster(const MonsterInfo& mon) override;
};

class TargeterSlouch : public TargeterRadius
{
public:
    TargeterSlouch();
    virtual aff_type is_affected(Vector2Int loc) override;
};

class TargeterMarionette : public TargeterSmite
{
public:
    TargeterMarionette();
    bool valid_aim(Vector2Int a) override;
};

class targeter_putrefaction : public TargeterSmite
{
public:
    targeter_putrefaction(int range);
    bool valid_aim(Vector2Int a) override;
};

class targeter_soul_splinter : public TargeterBeam
{
public:
    targeter_soul_splinter(const Actor *act, int r);
    bool affects_monster(const MonsterInfo& mon) override;
};

class targeter_surprising_crocodile : public TargeterSmite
{
public:
    targeter_surprising_crocodile(const Actor* caster);
    bool valid_aim(Vector2Int a) override;
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
private:
    vector<Vector2Int> landing_spots;
};

class targeter_wall_arc : public TargeterSmite
{
public:
    targeter_wall_arc(const Actor* caster, int num_walls);
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;
private:
    vector<Vector2Int> spots;
    int num_walls;
};

class targeter_tempering : public TargeterSmite
{
public:
    targeter_tempering();
    bool valid_aim(Vector2Int a) override;
    bool preferred_aim(Vector2Int a) override;
};

class targeter_piledriver : public TargeterSmite
{
public:
    targeter_piledriver();
    bool valid_aim(Vector2Int a) override;
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;

private:
    int piledriver_lengths[8];
    vector<Vector2Int> spots;
};

class targeter_teleport_other : public TargeterSmite
{
public:
    targeter_teleport_other(const Actor *act, int range);
    bool valid_aim(Vector2Int a) override;
    bool preferred_aim(Vector2Int a) override;
};

class targeter_malign_gateway : public Targeter
{
public:
    targeter_malign_gateway(Actor& caster);
    aff_type is_affected(Vector2Int loc) override;
    bool valid_aim(Vector2Int) override { return true; }
};

class targeter_watery_grave : public TargeterRadius
{
public:
    targeter_watery_grave();
    aff_type is_affected(Vector2Int loc) override;
};

class targeter_bestial_takedown : public TargeterSmite
{
public:
    targeter_bestial_takedown();
    bool valid_aim(Vector2Int a) override;
    bool set_aim(Vector2Int a) override;
    aff_type is_affected(Vector2Int loc) override;

private:
    vector<Vector2Int> landing_spots;
};

class targeter_paragon_deploy : public TargeterSmite
{
public:
    targeter_paragon_deploy(int range);
    bool valid_aim(Vector2Int a) override;
};
