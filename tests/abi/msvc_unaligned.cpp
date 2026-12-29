// Both compilers provide and consume these names. Keep the buffer
// misaligned and check the neighboring bytes as well as the loaded value.
namespace wire {
#pragma pack(push, 1)
struct Packet {
  unsigned char start;
  int value;
  unsigned char end;
};
#pragma pack(pop)
static_assert(sizeof(Packet) == 6);
template<class T> struct Tag {};
struct Item { int value; };
using Address = int __unaligned *;
extern __unaligned int number;
extern Address bytes;
extern int __unaligned table[3];
int select(int *);
int select(Address);
int select(Tag<__unaligned int>);
int select(Tag<Address>);
void store(Address, int);
int read(const __unaligned int &);
int read(const __unaligned int (&)[3]);
int field(__unaligned int Item::*, Item *);
int indirect(int * __unaligned *);
Address offset(__unaligned Packet *);
Address identity(Address, Address);

#ifdef PROVIDER
__unaligned int number = 37;
Address bytes = &number;
int __unaligned table[3] = {10, 12, 20};
int select(int *) { return 2; }
int select(Address) { return 40; }
int select(Tag<__unaligned int>) { return 18; }
int select(Tag<Address>) { return 24; }
void store(Address p, int v) { *p = v; }
int read(const __unaligned int &v) { return v; }
int read(const __unaligned int (&a)[3]) { return a[0] + a[1] + a[2]; }
int field(__unaligned int Item::*p, Item *x) { return x->*p; }
int indirect(int * __unaligned *p) { return **p; }
Address offset(__unaligned Packet *p) { return &p->value; }
Address identity(Address a, Address b) { return a == b ? a : nullptr; }
#endif
}

#ifndef PROVIDER
int main() {
  using namespace wire;
  alignas(8) Packet p{17, 0, 31};
  auto a = offset(&p);
  if (identity(a, &p.value) != a || a == nullptr)
    return 1;
  store(a, 0x12345678);
  if (p.start != 17 || p.end != 31 || read(p.value) != 0x12345678)
    return 2;
  if (bytes != &number || read(*bytes) != 37 || read(table) != 42)
    return 3;
  int local = 21;
  int * __unaligned ptr = &local;
  Item i{21};
  if (indirect(&ptr) + field(&Item::value, &i) != 42)
    return 4;
  if (select(Tag<__unaligned int>{}) + select(Tag<Address>{}) != 42)
    return 5;
  return select(&local) + select(a);
}
#endif
