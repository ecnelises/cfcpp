/* cf-test
purpose = "Order indirect values and plain operands with synthesized three-way comparison, preserve equality exception specifications and honor disabled or throwing hash specializations"
clauses = ["indirect", "indirect.relops", "indirect.comp.with.t", "indirect.hash"]
mode = "run"
result = 42
years = [26]
hosted = true
reference_requires = {__cpp_lib_indirect = 202502}
*/
#include <compare>
#include <functional>
#include <memory>
#include <type_traits>
#include <utility>

struct Key {
  int n;
  constexpr bool operator<(const Key &k) const { return n < k.n; }
  constexpr bool operator==(const Key &k) const noexcept { return n == k.n; }
};
struct Disabled {};
template <> struct std::hash<Key> {
  std::size_t operator()(const Key &k) const { throw k.n; }
};

constexpr bool order() {
  std::indirect<Key> a(Key{3}), b(Key{7});
  static_assert(std::is_same_v<decltype(a <=> b), std::weak_ordering>);
  static_assert(std::is_same_v<decltype(a <=> Key{}), std::weak_ordering>);
  static_assert(noexcept(a == b));
  static_assert(noexcept(a == Key{}));
  if (!(a < b && b > Key{3} && Key{7} > a && a == Key{3}))
    return false;
  std::indirect<Key> first(std::move(a)), second(std::move(b));
  return (a <=> b) == 0 && a < first && second > b && a < Key{0} &&
         (first <=> Key{3}) == 0 && Key{0} > b;
}
static_assert(order());
static_assert(
    !std::is_default_constructible_v<std::hash<std::indirect<Disabled>>>);

int main() {
  std::indirect<Key> a(Key{42});
  std::hash<std::indirect<Key>> h;
  try {
    (void)h(a);
  } catch (int value) {
    return value;
  }
  return 0;
}
