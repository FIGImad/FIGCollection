namespace FIGCommon.Utilities
{
    public class CircularBuffer<T>
    {
        private readonly T?[] _buffer;
        private readonly IReadOnlyList<T?> _items;
        private int _count;
        private readonly bool _useRingStorage;
        private int _head;

        // Opt-in keeps the original constructor/storage behavior for existing plugins.
        public CircularBuffer(int capacity, bool useRingStorage) : this(capacity)
        {
            _useRingStorage = useRingStorage;
            if (useRingStorage) _items = new RingItems(this);
        }

        private int PhysicalIndex(int index)
        {
            int offset = _head + index;
            return offset >= _buffer.Length ? offset - _buffer.Length : offset;
        }

        private sealed class RingItems(CircularBuffer<T> owner) : IReadOnlyList<T?>
        {
            public int Count => owner._buffer.Length;
            public T? this[int index] => (uint)index < (uint)Count
                ? owner._buffer[owner.PhysicalIndex(index)] : throw new ArgumentOutOfRangeException(nameof(index));
            public IEnumerator<T?> GetEnumerator()
            {
                for (int i = 0; i < Count; i++) yield return this[i];
            }
            System.Collections.IEnumerator System.Collections.IEnumerable.GetEnumerator() => GetEnumerator();
        }

        public CircularBuffer(int capacity)
        {
            _buffer = new T[capacity];
            _items = Array.AsReadOnly(_buffer);
            _count = 0;
        }

        public CircularBuffer(CircularBuffer<T> rec)
        {
            _count = rec._count;
            _buffer = new T[rec._buffer.Length];
            _items = Array.AsReadOnly(_buffer);
            Array.Copy(rec._buffer, 0, _buffer, 0, _buffer.Length);
            _useRingStorage = rec._useRingStorage;
            _head = rec._head;
            if (_useRingStorage) _items = new RingItems(this);
        }

        public void AddToFront(T? item)
        {
            if (_useRingStorage)
            {
                _head = _head == 0 ? _buffer.Length - 1 : _head - 1;
                _buffer[_head] = item;
                _count = Math.Min(_count + 1, _buffer.Length);
                return;
            }
            // Shift right
            Array.Copy(_buffer, 0, _buffer, 1, _buffer.Length - 1);
            _buffer[0] = item;
            _count = Math.Min(_count + 1, _buffer.Length);
        }

        // Remove item from front (shifts all items left)
        public void RemoveFromFront()
        {
            if (_count == 0)
                return;

            if (_useRingStorage)
            {
                _buffer[_head] = default;
                _head = PhysicalIndex(1);
                _count--;
                return;
            }

            // Shift left
            Array.Copy(_buffer, 1, _buffer, 0, _buffer.Length - 1);
            _buffer[_buffer.Length - 1] = default;
            _count--;
        }

        // clear, remove all items (or set values to default if T is a value type)
        public void Clear()
        {
            if (_count == 0)
                return;

            for (int i = 0; i < _buffer.Length; i++)
            {
                _buffer[i] = default;
            }
            _count = 0;
            _head = 0;
        }

        // Remove item from specific index
        public void RemoveAt(int index)
        {
            if (index < 0 || index >= _count)
                throw new ArgumentOutOfRangeException(nameof(index));

            if (_useRingStorage)
            {
                if (index == 0) { RemoveFromFront(); return; }
                for (int i = index; i < _count - 1; i++)
                    _buffer[PhysicalIndex(i)] = _buffer[PhysicalIndex(i + 1)];
                _buffer[PhysicalIndex(_count - 1)] = default;
                _count--;
                return;
            }

            // Shift items after the index left
            Array.Copy(_buffer, index + 1, _buffer, index, _buffer.Length - index - 1);
            _buffer[_buffer.Length - 1] = default;
            _count--;
        }

        public bool TryPeekLast(out T? item)
        {
            if (_count == 0)
            {
                item = default;
                return false;
            }
            item = _items[0];
            return true;
        }

        public bool TryPeekFirst(out T? item)
        {
            if (_count == 0)
            {
                item = default;
                return false;
            }
            item = _items[_count - 1];
            return true;
        }

        public bool TryPeek(int ndx, out T? item)
        {
            if (_count == 0 || ndx < 0 || ndx >= _count)
            {
                item = default;
                return false;
            }
            item = _items[ndx];
            return true;
        }

        public IReadOnlyList<T?> Items => _items;
        public int Count => _count;
    }
}
