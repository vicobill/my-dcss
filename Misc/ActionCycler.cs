using System.Collections.Generic;

namespace Hmls.Gameplay
{
    public class VAction
    {
        public Dist traget;
        public ActionCycler default_fire_context;
    }

    public class ActionCycler
    {
        private VAction current;
        private List<VAction> history;
    }
}
