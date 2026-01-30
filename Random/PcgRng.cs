namespace Hmls.Gameplay
{
    public class PcgRng
    {
        public PcgRng()
        {
            state = 0;
            inc = 1;
            count = 0;
        }
        public PcgRng(ulong init_state, ulong sequence)
        {
            inc = sequence << 1 | 1;
            get_uint32();
            state += init_state;
            get_uint32();
            count = 0;
        }
        public PcgRng(ulong init_state)
        : this(init_state, 2305843009213693951)
        // Largest Mersenne prime under 64-bits.
        {
        }

        public uint get_uint32()
        {
            count++;
            ulong oldstate = state;
            state = oldstate * 6364136223846793005 + (inc | 1);
            ulong xorshifted = ((oldstate >> 18) ^ oldstate) >> 27;
            ulong rot = (oldstate >> 59);
            return (uint)((xorshifted >> rot) | (xorshifted << ((-rot) & 31)));
        }
        public uint get_bounded_uint32(uint bound)
        {
            uint x = get_uint32();
            ulong m = x * bound;
            uint l = (uint)m;
            if (l < bound)
            {
                uint t = -bound;
                if (t > bound)
                {
                    t -= bound;
                    if (t >= bound)
                        t %= bound;
                }

                while (l < t)
                {
                    x = get_uint32();
                    m = x * bound;
                    l = (uint)m;
                }
            }
            return m >> 32;
        }
        public ulong get_uint64()
        {
            return (ulong)get_uint32() << 32 | get_uint32();
        }
        public ulong get_bounded_uint64(ulong bound)
        {
            return (ulong)get_bounded_uint32((uint)(bound >> 32)) << 32 | get_bounded_uint32((uint)(bound & 0xffffffff));
        }

        public static uint min => 0;
        public static uint max => 0xffffffff;

        public ulong state { get; private set; }
        public ulong inc { get; private set; }
        public ulong count { get; private set; }
    }
}
