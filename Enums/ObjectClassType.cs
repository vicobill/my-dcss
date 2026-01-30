namespace Hmls.Gameplay
{
    public enum EObjectClassType : byte
    {
        OBJ_WEAPONS,
        OBJ_MISSILES,
        OBJ_ARMOUR,
        OBJ_WANDS,
        OBJ_FOOD,
        OBJ_SCROLLS,
        OBJ_JEWELLERY,
        OBJ_POTIONS,
        OBJ_BOOKS,
        OBJ_STAVES,
        OBJ_ORBS,
        OBJ_MISCELLANY,
        OBJ_CORPSES,
        OBJ_GOLD,
        OBJ_RODS,
        OBJ_RUNES,
        OBJ_TALISMANS,
        OBJ_GEMS,
        OBJ_GIZMOS,
        OBJ_BAUBLES,
        NUM_OBJECT_CLASSES,
        OBJ_UNASSIGNED = 100,
        OBJ_RANDOM,      // used for blanket random sub_type .. see dungeon::items()
        OBJ_DETECTED,
    }
}
