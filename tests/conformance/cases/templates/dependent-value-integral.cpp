/* cf-test
purpose = "Substitute integral non-type template parameters, hex literals, and comparison or logical expressions in aliases and aggregate class templates."
clauses = ["temp.arg.nontype", "temp.alias", "temp.inst"]
mode = "run"
result = 42
*/
template <class T, unsigned N, bool Extra = (N > 2u),
          unsigned long ExtraWide = 0UL>
struct Buffer {};

template <class T, unsigned N, bool Extra = (N > 2u),
          long long Shift = 0LL + (N == 0x2u)>
using Slab = T[N + Extra + Shift];

template <class T, unsigned N, bool Large = !false && (N >= 0x1eU)>
struct Sized {
  T data[N + 12u * Large];
};

template <class T, unsigned long N, long long M = 2LL> struct Wide {
  T items[N + M];
};

static_assert(sizeof(Slab<char, 4u>) == 5);
static_assert(sizeof(Slab<char, 2u>) == 3);
static_assert(sizeof(Sized<char, 0x1eU>) == 42);
static_assert(sizeof(Wide<char, 40UL>) == 42);

int main() {
  Sized<char, 0x1eU> s{};
  Wide<char, 40UL> w{};
  Slab<char, 4u> a{};
  Slab<char, 2u> b{};
  return int(sizeof(s) == 42 && sizeof(w) == 42 && sizeof(a) == 5 &&
             sizeof(b) == 3) *
         42;
}
