using System.Buffers.Binary;

namespace FIGSignalBacktest;

// FIGDATA v3 wire codec. All transformations preserve the original word bits.
// No quantization, decimal rounding, platform compression APIs or native DLLs.
internal static class FigDataBlockCodec
{
    public const int Rows = 4096;
    public const uint Raw = 0, Constant = 1, Runs = 2, Xor = 3, Integers = 4, Null = 5;
    internal static ulong Word(ReadOnlySpan<byte> bytes, int stride)
        => stride == 8 ? BinaryPrimitives.ReadUInt64LittleEndian(bytes) : BinaryPrimitives.ReadUInt32LittleEndian(bytes);
    private static int Varint(Span<byte> target, ulong value)
    {
        int n = 0;
        while (value >= 128) { target[n++] = (byte)(value | 128); value >>= 7; }
        target[n++] = (byte)value;
        return n;
    }
    public static ReadOnlySpan<byte> Encode(ReadOnlySpan<byte> source, uint type,
        Span<byte> runs, Span<byte> xor, Span<byte> integers, out uint encoding)
    {
        int stride = type <= 2 ? 8 : 4, count = source.Length / stride;
        if (count == 0 || source.Length % stride != 0) throw new InvalidDataException("Invalid FIGDATA block.");
        ulong first = Word(source, stride);
        int end = stride;
        while (end < source.Length && Word(source[end..], stride) == first) end += stride;
        if (end == source.Length) { encoding = Constant; return source[..stride]; }

        int r = 0, x = stride, integerBytes = 0;
        source[..stride].CopyTo(xor);
        ulong previous = first;
        bool integral = true;
        for (int i = 0; i < count;)
        {
            ulong value = Word(source[(i * stride)..], stride);
            int length = 1;
            while (i + length < count && Word(source[((i + length) * stride)..], stride) == value) length++;
            r += Varint(runs[r..], (uint)length);
            source.Slice(i * stride, stride).CopyTo(runs[r..]); r += stride;
            i += length;
        }
        for (int i = 0; i < count; i++)
        {
            ulong bits = Word(source[(i * stride)..], stride);
            if (i > 0) x += Varint(xor[x..], bits ^ previous);
            previous = bits;
            if (!integral) continue;
            long value;
            if (type == 2)
            {
                double number = BitConverter.UInt64BitsToDouble(bits);
                // The upper endpoint is exclusive: double rounds long.MaxValue to 2^63.
                if (!double.IsFinite(number) || number < -9223372036854775808d || number >= 9223372036854775808d)
                { integral = false; continue; }
                value = (long)number;
                if (BitConverter.DoubleToUInt64Bits((double)value) != bits) { integral = false; continue; }
            }
            else value = unchecked((long)bits);
            integerBytes += Varint(integers[integerBytes..], unchecked(((ulong)value << 1) ^ (ulong)(value >> 63)));
        }
        encoding = Raw;
        ReadOnlySpan<byte> best = source;
        if (r < best.Length) { best = runs[..r]; encoding = Runs; }
        if (x < best.Length) { best = xor[..x]; encoding = Xor; }
        if (integral && integerBytes < best.Length) { best = integers[..integerBytes]; encoding = Integers; }
        return best;
    }
}
