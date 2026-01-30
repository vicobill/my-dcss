using System.Runtime.InteropServices;

namespace Hmls.Gameplay
{
    public class CVar
    {
        public string name;
        public string value;
        public string brief;
        public string description;
    }


    public enum EScalarType : byte
    {
        Void,
        // uint8..64, 
        U8, U16, U32, U64,
        // int8..64
        I8, I16, I32, I64,
        // f32..64
        F32, F64,
        // string
        Str,
        // vector2..4
        V2, V3, V4,
        // matrix2x2..4x4
        M22, M23, M33, M34, M44,
    }

    public class ScalarValue
    {
        
        public EScalarType scalarType;
        [StructLayout(LayoutKind.Explicit)]
        public struct Scalar
        {
            [FieldOffset(0)]
            public byte b;
            [FieldOffset(0)]
            public ushort s;
            [FieldOffset(0)]
            public uint i;
            [FieldOffset(0)]
            public ulong l;
            [FieldOffset(0)]
            public float f;
            [FieldOffset(0)]
            public double d;
        }
        public Scalar scalar;
        public string s;


        
        public uint GetU32()
        {
            return (uint)scalar.i;
        }
        public void SetU32(uint n)
        {
           
            scalar.i = n;
        }
    }
}
