/* cf-test
purpose = "Copy and move a captured sequence, preserve native handles and swap without invalidating iterators."
clauses = ["stacktrace.basic.mod", "stacktrace.basic.cons", "stacktrace.basic.hash", "stacktrace.basic.nonmem", "stacktrace.basic.cmp"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <stacktrace>
#include <utility>
using S = std::stacktrace;
static_assert(std::is_nothrow_default_constructible_v<S>);
static_assert(std::is_nothrow_move_constructible_v<S>);
static_assert(std::is_nothrow_move_assignable_v<S>);
int main() {
  auto a = S::current();
  S b = a, c;
  c = a;
  if (c != a || (b <=> a) != 0 || std::hash<S>()(a) != std::hash<S>()(c))
    return 1;
  auto p = b.begin();
  S d(std::move(b));
  S e;
  e = std::move(c);
  S f;
  std::swap(f, d);
  if (!d.empty() || f.begin() != p || f != a ||
      f[0].native_handle() != a[0].native_handle())
    return 2;
  e.swap(d);
  return d == a && e.empty() ? 42 : 3;
}
