using UnityEngine;

namespace Hmls.Gameplay
{

    // input and output to targeting actions
    // TODO: rename, move to its own .h, remove camel case
    // For the exact details of interactive vs non-interactive targeting, see
    // dist::needs_targeting() in directn.cc.
    public class Dist
    {

        public bool isMe()
        {
            // We hack the decision as to whether to use delta or target by
            // assuming that we use delta only if target hasn't been touched.
            return isValid && !isCancel
                   && (target == Player.you.pos()
                       || (target.origin() && delta.origin()));
        }
        public bool needs_targeting()
        {
            return interactive || !Coord.in_bounds(target) && !find_target;
        }

        public bool isValid;       // output: valid target chosen?
        public bool isTarget;      // output: target (true), or direction (false)?
        public bool isEndpoint;    // input: Does the player want the attack to stop at target?
        public bool isCancel;      // output: user cancelled (usually <ESC> key)
        public bool choseRay;      // output: user wants a specific beam
        public bool interactive;   // input and output: if true, forces an interactive Targeter.
                            // behavior when false depends on `target` and `find_target`.
                            // on output, whether an interactive Targeter was chosen.

        public Vector2Int target;   // input and output: target x,y or logical extension of beam to map edge
        public Vector2Int delta;    // input and output: delta x and y if direction - always -1,0,1
        public RayDef ray;        // output: ray chosen if necessary
        public bool find_target;   // input: use the Targeter to find a target, possibly by modifying `target`.
                            // requests non-interactive mode, but does not override `interactive`.
        public ActionCycler fire_context;
        // input: if triggered from the action system, what the
        // quiver was that triggered it. May be nullptr.
        // sort of ugly to have this here...
        public int cmd_result;     // output: a resulting command. See quiver::action_cycler::target for
                            // which commands may be handled and how. This is an `int` for include
                            // order reasons, unfortunately
    };

}
