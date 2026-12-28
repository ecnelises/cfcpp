/* cf-test
purpose = "Traits distinguish explicit qualification adjustments from pointer conversions and unsafe nested qualifications."
clauses = ["over.match.conv", "conv.qual", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Source {
  explicit operator int *() noexcept;
};
struct Deep {
  explicit operator int **();
};
struct C {
  int *slot;
};
struct Field {
  explicit operator int *C::*() noexcept;
};
using Safe = const int *const C::*;
using Unsafe = const int *C::*;
static_assert(std::is_nothrow_constructible_v<const int *, Source>);
static_assert(!std::is_convertible_v<Source, const int *>);
static_assert(!std::is_constructible_v<void *, Source>);
static_assert(!std::is_constructible_v<bool, Source>);
static_assert(std::is_constructible_v<const int *const *, Deep>);
static_assert(!std::is_constructible_v<const int **, Deep>);
static_assert(std::is_nothrow_constructible_v<Safe, Field>);
static_assert(!std::is_constructible_v<Unsafe, Field>);
static_assert(std::is_convertible_v<decltype(&C::slot), Safe>);
static_assert(!std::is_convertible_v<decltype(&C::slot), Unsafe>);
int main() { return 42; }
