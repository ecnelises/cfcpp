#if !__has_builtin(__builtin_clear_padding) ||                                 \
    !__has_builtin(__builtin_zero_non_value_bits)
#error missing representation operations
#endif

using Byte = unsigned char;
struct Entry {
  Byte key;
  unsigned value;
  unsigned short tail;
};
static_assert(sizeof(Entry) == 12);
struct Bits {
  Byte low : 3;
  Byte : 2;
  Byte high : 1;
  Byte : 2;
};
union Variant {
  Entry entry;
  unsigned short other;
};
struct Record {
  Entry entries[2];
  Bits bits;
  Byte last;
};
struct Empty {};
struct Derived : Empty {
  Byte key;
  int value;
};

template <class T> Byte *paint(T &item) {
  auto p = reinterpret_cast<Byte *>(&item);
  for (unsigned i = 0; i < sizeof(T); ++i)
    p[i] = 255;
  return p;
}
template <class T> void normalize(T *p) { ::__builtin_zero_non_value_bits(p); }
template <class T> void clear(T *p) { ::__builtin_clear_padding(p); }

int main() {
  Record r{};
  auto raw = paint(r);
  normalize(&r);
  for (int i = 0; i < 24; ++i) {
    int j = i % 12;
    if (raw[i] != ((j == 0 || (j >= 4 && j < 10)) ? 255 : 0))
      return 1;
  }
  if (raw[24] != 0x27 || raw[25] != 255 || raw[26] || raw[27])
    return 2;

  Variant u{};
  auto bytes = paint(u);
  normalize(&u);
  for (auto i = 0; i < 12; ++i)
    if (bytes[i] != 255)
      return 3;
  clear(&u);
  if (bytes[0] != 255 || bytes[1] != 255 || bytes[2] || bytes[3] ||
      bytes[9] != 255 || bytes[10] || bytes[11])
    return 4;

  Entry rows[3]{};
  auto data = paint(rows);
  clear(&rows);
  if (data[11] || data[12] != 255 || data[13] || data[33] != 255 || data[35])
    return 5;

  int side = 0;
  __builtin_clear_padding(rows + side++);
  __builtin_zero_non_value_bits(&side);
  if (side != 1)
    return 6;
  Derived d{};
  auto object = paint(d);
  clear(&d);
  if (object[0] != 255 || object[1] || object[2] || object[3] ||
      object[4] != 255)
    return 7;
  return 42;
}
