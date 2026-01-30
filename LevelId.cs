namespace Hmls.Gameplay
{
   public struct LevelId
    {
        public EBranchType branch;
        public int depth;

        public static LevelId current()
        {
            var ret = new LevelId(G.you.where_are_you, G.you.depth);
            return ret;
        }

        public LevelId get_next_level_id(CoordDef pos)
        {
            int gridc = G.env.grid(pos);
            LevelId id = current();
            if (gridc == Branch.branches[id.branch].exit_stairs)
                return Stairs.stair_destination(pos);

            if (gridc == EDungeonFeatureType.DNGN_ENTER_PORTAL_VAULT)
                return Stairs.stair_destination(pos);

            if (gridc == DungenFeatureType.DNGN_EXIT_THROUGH_ABYSS)
                return new LevelId(EBranchType.BRANCH_ABYSS, 1);

            // TODO: ???
        }

        public LevelId()
        {
            branch = EBranchType.BRANCH_DUNGEON;
            depth = -1;
        }

        public LevelId(EBranchType branch, int depth = 1)
        {
            this.branch = branch;
            this.depth = depth;
        }

        public static LevelId parse_level_id(string s);

        public static LevelId from_packed_place(ushort place);

        public string describe(bool long_name = false, bool with_number = true);

        public void clear()
        {
            branch = EBranchType.BRANCH_DUNGEON;
            depth = -1;
        }

public int absdepath();

public bool is_valid()
        {
            return branch < EBranchType.NUM_BRANCHES && depth > 0;
        }

        public static bool operator ==(in LevelId a, in LevelId b)
        {
            return a.branch == b.branch && a.depth == b.depth;
        }

        public static bool operator !=(in LevelId a, in LevelId b)
        {
            return !(a == b);
        }
        public static bool operator <(in LevelId a, in LevelId b)
        {
            return a.branch < b.branch || (a.branch == b.branch && a.depth < b.depth);
        }
    }


public struct LevelPos
    {
        public LevelId id;
        public CoordDef pos;

        public LevelPos()
        {
            id = new LevelId();
            pos.x = pos.y = -1;
        }
        public LevelPos(LevelId id, CoordDef coord)
        {
            this.id = id;
            this.pos = coord;
        }

        public LevelPos(LevelId id)
        {
            this.id = id;
            pos.x = pos.y = -1;
        }

        public static LevelPos current();

        public static bool operator ==(in LevelPos a, in LevelPos b)
        {
            return a.id == b.id && a.pos == b.pos;
        }

        public static bool operator !=(in LevelPos a, in LevelPos b)
        {
            return !(a == b);
        }

        public static bool operator <(in LevelPos a, in LevelPos b)
        {
            return a.id < b.id || (a.id == b.id && a.pos < b.pos);
        }

        public bool is_valid()
        {
            return id.depth > -1 && pos.x != -1 && pos.y != -1;
        }

        public bool is_on(LevelId id)
        {
            return this.id == id;
        }

        public void clear()
        {
            id.clear();
            pos = new CoordDef(-1, -1);
        }




    }

}
