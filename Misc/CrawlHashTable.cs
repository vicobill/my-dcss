using System.Collections.Generic;
using System.Runtime.InteropServices;

namespace Hmls.Gameplay
{

    [StructLayout(LayoutKind.Explicit)]
    public unsafe struct StoreUnion
    {
        [FieldOffset(0)]
        public bool boolean;
        [FieldOffset(0)]
        public byte _byte;
        [FieldOffset(0)]
        public short _short;
        [FieldOffset(0)]
        public int _int;
        [FieldOffset(0)]
        public float _float;
        [FieldOffset(0)]
        public ulong _int64;
        [FieldOffset(0)]
        public void* ptr;
    };

    public class CrawlStoreValue
    {

    }

    public class CrawlHashTable : Dictionary<string, CrawlStoreValue>
    {

    }
}
