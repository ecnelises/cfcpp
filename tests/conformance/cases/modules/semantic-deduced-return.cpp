/* cf-test
purpose = "Support auto and decltype(auto) return types in semantic templates"
clauses = ["module.interface", "dcl.spec.auto", "temp.deduct"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_deduced_return.cppm"]
*/
#include <type_traits>
import semantic_deduced_return;

static_assert(std::is_same_v<decltype(add_auto(1, 2.5)), double>);
static_assert(add_auto(1, 2.5) == 3.5);
static_assert(std::is_same_v<decltype(pick_auto(short(1), 2)), int>);
static_assert(pick_auto(short(1), 2) == 2);
static_assert(pick_auto(5L, 2) == 5L);
static_assert(std::is_same_v<decltype(noop_auto(std::declval<int &>())), void>);

static_assert(DeducedBox<int>{21}.doubled() == 42);
static_assert(std::is_same_v<decltype(DeducedBox<int>{21}.copy_val()), int>);
static_assert(std::is_same_v<decltype(DeducedBox<int>{21}.ref()), int &>);
static_assert(std::is_same_v<decltype(DeducedBox<short>{3}.scaled(4)), int>);
static_assert(DeducedBox<short>{3}.scaled(4) == 12);

constexpr int test_constexpr() {
  int x = 10;
  noop_auto(x);
  fwd_ref(x) = 42;
  DeducedBox<int> b{1};
  b.ref() = x;
  return b.ref();
}
static_assert(test_constexpr() == 42);

static_assert(abbrev_add(1, 2.5) == 3.5);
static_assert(abbrev_wide(41) == 42);
template <class T>
constexpr bool can_call_wide = requires(T x) { abbrev_wide(x); };
static_assert(can_call_wide<int>);
static_assert(!can_call_wide<short>);

constexpr int test_abbrev() {
  int x = 1;
  abbrev_ref(x) = 42;
  return x;
}
static_assert(test_abbrev() == 42);

int main() {
  int x = 5;
  noop_auto(x);
  fwd_ref(x) += 15;
  abbrev_ref(x) = 21;
  DeducedBox<int> b{x};
  b.ref() = 21;
  return (b.doubled() == 42 && pick_auto(short(1), 42) == 42 &&
          b.scaled(2) == 42 && abbrev_wide(41) == 42)
             ? 0
             : 1;
}
