using System.Collections.Generic;

namespace Hmls.Gameplay
{
    public class GameOptions :BaseGameOptions
    {
        public Dictionary<EDungeonFeatureType, FeatureDef> feature_color_overrides,

            string crawl_dir_option,
            string save_dir_option,
            string macro_dir_option,
            string save_dir,
            string macro_dir,
            string morgue_dir,
            string shared_dir

    }
}
