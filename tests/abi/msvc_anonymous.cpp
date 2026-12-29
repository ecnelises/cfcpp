// An anonymous struct injects names while keeping one layout slot.
// Pass addresses, packed fields and data-member pointers across the ABI.
#include <cstddef>

namespace layout {
struct Pair {
  char tag;
  struct {
    short first;
    int second;
  };
  unsigned char tail;
};
struct Header {
  unsigned size;
  union {
    unsigned flags;
    struct {
      unsigned kind : 4;
      unsigned mode : 7;
      unsigned high : 21;
    };
  };
  unsigned end;
};
#pragma pack(push, 1)
struct Wire {
  unsigned char guard;
  union {
    unsigned word;
    struct {
      unsigned short lo;
      unsigned short hi;
    };
  };
  unsigned char end;
};
#pragma pack(pop)
static_assert(sizeof(Pair) == 16 && alignof(Pair) == 4);
static_assert(offsetof(Pair, first) == 4);
static_assert(offsetof(Pair, second) == 8);
static_assert(offsetof(Pair, tail) == 12);
#if defined(_MSC_VER) || defined(__CFCPP_MSVC_ABI__)
static_assert(sizeof(int Pair::*) == 4);
#else
static_assert(sizeof(int Pair::*) == 8);
#endif
static_assert(sizeof(Header) == 12 && offsetof(Header, end) == 8);
static_assert(sizeof(Wire) == 6 && offsetof(Wire, hi) == 3);
int Pair::*which();
int combine(const Pair &, int Pair::*);
void put(Header &);
unsigned inspect(const Header &);
void change(Wire *);
unsigned short *address(Wire &);

#ifdef PROVIDER
int Pair::*which() { return &Pair::second; }
int combine(const Pair &p, int Pair::*member) {
  return member ? p.first + p.*member : -1;
}
void put(Header &h) {
  h.kind = 9;
  h.mode = 77;
  h.high = 0x154321;
}
unsigned inspect(const Header &h) {
  return h.kind | (h.mode << 4) | (h.high << 11);
}
void change(Wire *p) { p->hi = 0x1234; }
unsigned short *address(Wire &p) { return &p.hi; }
#endif
}

#ifndef PROVIDER
int main() {
  using namespace layout;
  Pair p{1, {19, 23}, 77};
  if (p.*which() != 23 || combine(p, nullptr) != -1)
    return 1;
  Header h{};
  h.size = 12;
  h.end = 0xfedcba98u;
  put(h);
  if (h.kind != 9 || h.mode != 77 || h.high != 0x154321 ||
      h.size != 12 || h.end != 0xfedcba98u)
    return 2;
  h.mode = 42;
  if (inspect(h) != (9u | (42u << 4) | (0x154321u << 11)))
    return 3;
  Wire packet{};
  packet.guard = 67;
  packet.end = 98;
  packet.lo = 0x9876;
  change(&packet);
  if (packet.hi != 0x1234 || packet.lo != 0x9876 ||
      packet.guard != 67 || packet.end != 98 || address(packet) != &packet.hi)
    return 4;
  return combine(p, &Pair::second);
}
#endif
