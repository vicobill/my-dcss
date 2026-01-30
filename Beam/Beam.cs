using System.Collections.Generic;
using System.Numerics;
using Hmls.Gameplay;

namespace Hmls.Gameplay
{
    public struct TracerInfo
    {
        public int count, power;
        public void reset()
        {

        }
    }

    public class BeamTracer
    {


        // Is this tracer collecting warnings to prompt the player with?
        public virtual bool is_collecting_warnings() { return false; }
        // Has the tracer hit an enemy worth caring about? Only needs to be
        // accurate when firing if `is_collecting_warnings` returns true.
        public virtual bool has_hit_foe() { return false; }
        // Should the beam stop at the target if there is a friendly monster
        // after it?
        public virtual bool should_stop() { return false; }
        // How many times the player was hit by this tracer.
        public virtual int player_hit_count() { return 0; }

        // Called when a meaningful target is affected
        public virtual void actor_affected(bool friendly_fire, int power)
        {

        }

        public virtual void player_hit(bool was_friendly = true)
        {

        }
        public virtual void monster_hit(Bolt Bolt, Monster mon)
        {

        }
        public virtual void blocked(string message)
        {

        }

    }



    // Used when casting a spell to check if the spell should be aborted
    public class PlayerBeamTracer : BeamTracer
    {
        public class bad_target
        {
            public Monster mon;
            public string adj;
            public string suffix;
            public bool penance;
        };
        public List<bad_target> bad_attack_targets;
        public Monster bad_charm_target ;
        public Monster god_hated_target ;
        public int hit_self_count = 0;
        public int foe_count = 0;
        public string blocked_message;
        public int blocked_count = 0;

        

        public override bool is_collecting_warnings() {return true;}

    public override bool has_hit_foe() ;
    public override bool should_stop();
    public override void actor_affected(bool friendly_fire, int power) ;
    public override void player_hit(bool was_friendly) ;
    public override void monster_hit(Bolt bolt, Monster mon) ;
    public override void blocked(string message) ;
    public bool has_any_warnings() ;
};

// Used to check if casting a spell might be useful
public class TargetingTracer : BeamTracer
{
    public TracerInfo foe_info;
    public TracerInfo friend_info;
    public bool abort_for_player = false;
    public int hurt_player_count = 0;


public override    bool has_hit_foe() ;
    public override void actor_affected(bool friendly_fire, int power) ;
    public override void player_hit(bool was_friendly) ;
    public override int player_hit_count() ;

    public ai_action::goodness good_to_fire(int foe_ratio) ;
};

}
