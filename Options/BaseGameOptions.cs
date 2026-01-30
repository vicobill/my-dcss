using System;
using System.Collections.Generic;
using System.Collections.Specialized;

namespace Hmls.Gameplay {

    public class BaseGameOptions
    {
        public virtual void reset_options()
        {
        }

        public StringDictionary named_options;
        public bool prefs_dirty;
        public string filename;
        public string basefilename;
        public int line_num;

        public void reset_loaded_state() { }
         
    }

    public class GameOption
    {
        internal HashSet<string> names;
        internal bool case_sensitive;
        internal bool loaded;
    }

    public class GameOption<T>:GameOption
    {
        internal T _value, _default_value;
    }

    public class DisabledGameOption :GameOption
    {

    }

    public class BoolGameOption : GameOption<bool>
    {
        
    }

    public class ColorGameOption : GameOption<uint>
    {
        private bool elemental;
    }

    public class IntGameOption:GameOption<int>
    {
        private int min_value;
        private int max_value;
        
    }

    public class StringGameOption : GameOption<string>
    {

    }

    public class MultiChoiseGameOption<T>:GameOption<T>
    {
        protected Dictionary<string, T> choices;
        protected bool normalize_bools;
    }
}
