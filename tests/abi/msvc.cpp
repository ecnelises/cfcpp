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
using Callback = int (*)(const int &, const int &);
namespace PEER {
#include "msvc.inc"
}
namespace OWN {
#include "msvc.inc"

int counter;
int data[3] = {13, 29, -1};
int add(const int &a, const int &b) { return a + b; }
long long add(long long a, int b) { return a + b; }
State call(Callback fn, int &out, const int &in, State s) {
  out = fn(in, data[1]);
  return s == State::ready ? State::done : State::ready;
}
double mix(int a, double b, float c, long long d, int e, double f, short g,
           unsigned char h) {
  return a + b + c + d + e + f + g + h;
}

int Number::count;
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
  return PEER::Number::count == 0 ? 0 : 5;
}
} // namespace OWN
} // namespace exchange

#ifdef __CFCPP__
int main() {
  if (int n = exchange::cf::run())
    return n;
  if (int n = exchange::msvc::run())
    return n + 10;
  return exchange::cf::counter == 1 && exchange::msvc::counter == 1 ? 42 : 20;
}
#endif
