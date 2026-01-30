namespace Hmls.Gameplay
{
    public class UnrandartEntry
    {
        public string name;        // true name of unrandart
        public string unid_name;   // un-id'd name of unrandart
        public string type_name;   // custom item type
        public string inscrip;     // extra inscription
        public string dbrand;      // description of extra brand
        public string descrip;     // description of extra power

        public int pref_max_level;

        public EObjectClassType base_type;
        public byte sub_type;
        EObjectClassType fallback_base_type;
        public byte fallback_sub_type;
        public int fallback_brand;
        public short plus;
        public short plus2;
        colour_t colour;

        short value;
        public ushort flags;

        short[] prpty = new short[(int)EArtefactPropType.ART_PROPERTIES];

        public delegate void equip_func_t(ItemDef item, ref bool show_msgs, bool unmeld);
        public delegate void unequip_func_t(ItemDef item, ref bool show_msgs);
        public delegate void world_reacts_func_t(ItemDef item);
        public delegate void melee_effects_func_t(ItemDef item, Actor attacker, Actor defender, bool mondied, int damage);
        public delegate void launch_func_t(Bolt beam);
        public delegate void death_effects_func_t(ItemDef item, Monster mons, KillerType killer);

        public equip_func_t equip_func;
        public unequip_func_t unequip_func;
        public world_reacts_func_t world_reacts_func;
        public melee_effects_func_t melee_effects;
        public launch_func_t launch;
        public death_effects_func_t death_effects;


    }
}
