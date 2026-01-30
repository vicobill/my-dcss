namespace Hmls.Gameplay
{
    public static class Los
    {
        // maximal LOS radius.
        // XXX: uses of this should be replaced depending on the intended behaviour,
        // with LOS_DEFAULT_RANGE or LOS_MAX_RANGE or possibly you.current_vision
        public const int LOS_RADIUS = 8;
        // LOS radius for 'normal' characters
        public const int LOS_DEFAULT_RANGE = 7;
        // maximal horizontal or vertical LOS range:
        //   a quadrant needs to fit inside an 2D array with
        //     0 <= x, y <= LOS_MAX_RANGE
        public const int LOS_MAX_RANGE = LOS_RADIUS;
        public const int ENV_SHOW_OFFSET = LOS_MAX_RANGE;
        public const int ENV_SHOW_DIAMETER = (ENV_SHOW_OFFSET * 2 + 1);

        public const int VIEW_BASE_WIDTH = 33;
        public const int VIEW_MIN_WIDTH = ENV_SHOW_DIAMETER;
        public const int VIEW_MIN_HEIGHT = ENV_SHOW_DIAMETER;
    }
}
