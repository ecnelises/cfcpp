#include <chrono>
#include <cstdio>
#include <limits>

namespace {
using namespace std::chrono;
using I = long long;
struct Epoch {};

// Split a signed count into whole groups and a signed residual before
// multiplication. Both products fit even at the endpoints in wide runs.
template <class Src, class Dest> bool check(I n, I mul, I div, bool wide) {
  I rest = n % div * mul;
  I trunc = n / div * mul + rest / div;
  I rem = rest % div;
  I down = trunc - (rem < 0);
  I up = trunc + (rem > 0);
  I from_down = rem < 0 ? rem + div : rem;
  I near = down;
  if (from_down * 2 > div || (from_down * 2 == div && down % 2))
    near = up;
  Src d(n);
  time_point<Epoch, Src> t(d);
  if (!wide && (duration_cast<Dest>(d).count() != trunc ||
                time_point_cast<Dest>(t).time_since_epoch().count() != trunc))
    return false;
  return floor<Dest>(d).count() == down && ceil<Dest>(d).count() == up &&
         round<Dest>(d).count() == near &&
         floor<Dest>(t).time_since_epoch().count() == down &&
         ceil<Dest>(t).time_since_epoch().count() == up &&
         round<Dest>(t).time_since_epoch().count() == near;
}
} // namespace

int main() {
  using A = duration<I, std::ratio<5, 11>>;
  using B = duration<I, std::ratio<6, 7>>;
  using C = duration<I, std::ratio<3, 8>>;
  using D = duration<I, std::ratio<1, 5>>;
  for (int i = 0; i < 16384; ++i) {
    I n = i - 8192;
    I outer = i % 2 ? std::numeric_limits<I>::min() + i / 2
                    : std::numeric_limits<I>::max() - i / 2;
    if (!check<A, B>(outer, 35, 66, true))
      return 1;
    if (!check<C, D>(n, 15, 8, false))
      return 2;
    if (!check<B, A>(n, 66, 35, false))
      return 3;
    if (!check<milliseconds, seconds>(n, 1, 1000, false))
      return 4;
  }
  std::puts("65536 tick conversions");
}
