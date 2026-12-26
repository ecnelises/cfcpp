// Compile twice. Both sides call the other compiler's definitions.
#if defined(__CFCPP_MSVC_ABI__)
#define OWN cf
#define PEER msvc
#elif defined(_MSC_VER) && defined(_M_X64)
#define OWN msvc
#define PEER cf
#else
#error expected x64 Microsoft ABI
#endif

namespace exchange {
enum class State : unsigned short { ready = 65530, done = 1 };
using Callback = int(__stdcall *)(const int &, const int &);
struct Sample {
  unsigned __int8 tag;
  long double value;
};
static_assert(sizeof(long double) == 8 && sizeof(Sample) == 16);
struct Empty {};
struct Byte {
  unsigned char x;
};
struct Half {
  short x;
};
struct Single {
  float x;
};
struct Pair {
  int x, y;
};
struct Small {
  char x, y, z;
};
struct Triple {
  int x, y, z;
};
namespace PEER {
#include "msvc.inc"
}
namespace OWN {
#include "msvc.inc"

int counter;
int data[3] = {13, 29, -1};
int __cdecl add(const int &a, const int &b) { return a + b; }
long long add(long long a, int b) { return a + b; }
State __fastcall call(Callback fn, int &out, const int &in, State s) {
  out = fn(in, data[1]);
  return s == State::ready ? State::done : State::ready;
}
__declspec(noinline) long double __stdcall
measure(Sample s, signed __int8 a, unsigned __int16 b, __int32 c, __int64 d) {
  return s.value + (s.tag + a + b + c + d);
}
double mix(int a, double b, float c, long long d, int e, double f, short g,
           unsigned char h) {
  return a + b + c + d + e + f + g + h;
}

int Number::count;
Empty mark(Empty, int &n) {
  ++n;
  return {};
}
Byte bump(Byte b) {
  ++b.x;
  return b;
}
Half bump(Half b) {
  ++b.x;
  return b;
}
Single bump(Single b) {
  b.x += 0.25f;
  return b;
}
Pair flip(Pair p) { return {p.y, p.x}; }
Triple collect(Byte a, Half b, Single c, Pair d, Triple e, Small f) {
  e.x += a.x + b.x;
  e.y += int(c.x) + d.x;
  e.z += d.y + f.x + f.y + f.z;
  return e;
}
Number::Number(int v) : n(v) { ++count; }
Number::~Number() { --count; }
int Number::scale(int v) { return v * 2; }
int Number::get() const & { return n; }
int Number::operator+(int v) const { return n + v; }
Number &Number::set(int v) {
  n = v;
  return *this;
}
Number *choose(Number *a, Number *b) { return a->n < b->n ? a : b; }
Pair Number::split(int extra) const { return {n, extra}; }
Single Number::scale(Single f) { return {f.x * n}; }
Triple Number::range(int a, int b) const { return {n, n + a, n + b}; }
Pair Number::fill(int x) { return {x, x}; }
Number make(int x) { return Number(x); }
int Lifetime::destroyed;
Lifetime::~Lifetime() { ++destroyed; }
int take(Lifetime v) { return v.n; }
int Copy::count;
Copy::Copy(int x) : n(x) { ++count; }
Copy::Copy(const Copy &other) : n(other.n) { ++count; }
Copy::~Copy() { --count; }
int inspect(Copy v) { return v.n + Copy::count; }

int run() {
  if (PEER::counter++ || PEER::add(PEER::data[0], PEER::data[1]) != 42 ||
      PEER::add(0x12345678ABCDEF00LL, -1) != 0x12345678ABCDEEFFLL)
    return 1;
  int out = 0;
  Callback cb = add;
  if (PEER::call(cb, out, PEER::data[0], State::ready) != State::done ||
      out != 42)
    return 2;
  if (PEER::mix(-1, 0.5, 2.25f, 4, -5, 0.25, -258, 255) != -2)
    return 3;
  {
    PEER::Number a(14), b(21);
    if (PEER::Number::count != 2 || PEER::choose(&a, &b) != &a ||
        PEER::Number::scale(b.get()) != 42 || a + 28 != 42 ||
        &b.set(out) != &b || b.n != 42)
      return 4;
  }
  if (PEER::Number::count != 0 || PEER::bump(Byte{249}).x != 250 ||
      PEER::bump(Half{-500}).x != -499 || PEER::bump(Single{1.5f}).x != 1.75f)
    return 5;
  Pair (*flip_pair)(Pair) = PEER::flip;
  Pair p = flip_pair(Pair{4, 9});
  Triple a = {1, 2, 3};
  Triple b = PEER::collect(Byte{250}, Half{-209}, Single{31.5f}, p, a,
                           Small{5, 10, 20});
  if (b.x != 42 || b.y != 42 || b.z != 42 || a.x != 1 || a.z != 3)
    return 6;
  {
    PEER::Number x = PEER::make(21);
    Pair s = x.split(14);
    Triple r = x.range(3, 7);
    // Passing an lvalue fixes the number of live objects independently
    // of temporary materialization and copy elision by the caller.
    PEER::Lifetime arg{42};
    if (s.x != 21 || s.y != 14 || r.x != 21 || r.y != 24 || r.z != 28 ||
        x.scale(Single{2.5f}).x != 52.5f || PEER::Number::fill(42).y != 42 ||
        PEER::take(arg) != 42)
      return 7;
    PEER::Copy c(40);
    if (PEER::inspect(c) != 42)
      return 8;
  }
  if (PEER::Copy::count || PEER::Number::count ||
      PEER::Lifetime::destroyed != 2)
    return 9;
  struct Tagged {
    int value;
    [[no_unique_address]] Empty marker;
  } tagged{42, PEER::mark({}, out)};
  if (tagged.value != 42 || out != 43)
    return 10;
  if (PEER::measure({255, 1.5L}, -128, 65535, -66000, 0x100000000LL) !=
      4294966959.5L)
    return 11;
  return 0;
}
} // namespace OWN
} // namespace exchange

#ifdef __CFCPP__
int main() {
  if (int n = exchange::cf::run())
    return n;
  if (int n = exchange::msvc::run())
    return n + 11;
  return exchange::cf::counter == 1 && exchange::msvc::counter == 1 ? 42 : 20;
}
#endif
