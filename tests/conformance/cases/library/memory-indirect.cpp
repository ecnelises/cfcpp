/* cf-test
purpose = "Support C++26 std::indirect with constexpr and runtime value semantics, valueless-after-move, initializer_list construction, stateful allocators, comparisons, hashing, deduction guides, and std::pmr::indirect."
clauses = ["indirect", "indirect.ctor", "indirect.assign", "indirect.obs", "indirect.relops", "indirect.comp.with.t", "indirect.hash"]
mode = "run"
result = 42
years = [26]
hosted = true
reference_requires = {__cpp_lib_indirect = 202502}
*/
#include <compare>
#include <initializer_list>
#include <memory>
#include <memory_resource>
#include <type_traits>
#include <utility>
#include <version>

static_assert(__cpp_lib_indirect >= 202502L);

struct SumBox {
  int value;
  constexpr SumBox(int v = 0) : value(v) {}
  constexpr SumBox(std::initializer_list<int> il, int extra) : value(extra) {
    for (int x : il)
      value += x;
  }
  constexpr bool operator==(const SumBox &other) const = default;
  constexpr auto operator<=>(const SumBox &other) const = default;
};

template <class T> struct StatefulAlloc {
  using value_type = T;
  using propagate_on_container_copy_assignment = std::true_type;
  using propagate_on_container_move_assignment = std::true_type;
  using propagate_on_container_swap = std::true_type;
  using is_always_equal = std::false_type;
  int id = 0;

  StatefulAlloc() = default;
  explicit StatefulAlloc(int i) : id(i) {}
  template <class U>
  StatefulAlloc(const StatefulAlloc<U> &other) noexcept : id(other.id) {}

  T *allocate(std::size_t n) { return std::allocator<T>{}.allocate(n); }
  void deallocate(T *p, std::size_t n) {
    std::allocator<T>{}.deallocate(p, n);
  }
  bool operator==(const StatefulAlloc &other) const noexcept {
    return id == other.id;
  }
};

constexpr int test_constexpr() {
  std::indirect<int> a(10);
  std::indirect<int> b = a;
  *b = 20;
  if (*a != 10 || *b != 20)
    return 1;
  std::indirect<SumBox> box(std::in_place, {3, 4, 5}, 6);
  if (box->value != 18)
    return 2;
  std::indirect<int> c(std::move(a));
  if (!a.valueless_after_move() || *c != 10)
    return 3;
  std::indirect<int> d(std::move(b));
  if (!b.valueless_after_move() || *d != 20)
    return 4;
  if (!(a == b) || !(a < c) || !(a < 0) || (a == 0))
    return 5;
  a = 12;
  if (a.valueless_after_move() || *a != 12 || !(a > c) || !(a == 12))
    return 6;
  swap(a, c);
  return *a + *c;
}

static_assert(test_constexpr() == 22);

int main() {
  std::indirect deduced(10);
  static_assert(std::is_same_v<decltype(deduced), std::indirect<int>>);

  StatefulAlloc<int> alloc1(1), alloc2(2);
  std::indirect<int, StatefulAlloc<int>> sa(std::allocator_arg, alloc1, 10);
  std::indirect<int, StatefulAlloc<int>> sb(std::allocator_arg, alloc2, 20);
  sb = sa;
  if (sb.get_allocator().id != 1 || *sb != 10)
    return 1;

  std::indirect<int, StatefulAlloc<int>> sc(std::allocator_arg, alloc2,
                                            std::move(sa));
  if (sc.get_allocator().id != 2 || *sc != 10)
    return 2;

  std::indirect<int, StatefulAlloc<int>> sd(std::allocator_arg, alloc1, 32);
  swap(sc, sd);
  if (sc.get_allocator().id != 1 || *sc != 32 || sd.get_allocator().id != 2 ||
      *sd != 10)
    return 3;

  std::pmr::indirect<int> pmr_val(std::allocator_arg,
                                  std::pmr::get_default_resource(), 42);
  if (*pmr_val != 42)
    return 4;

  std::indirect<int> moved_from(std::move(deduced));
  std::indirect<int> second(27);
  std::indirect<int> moved_again(std::move(second));
  std::hash<std::indirect<int>> h;
  if (deduced != second || h(deduced) != h(second) ||
      h(moved_from) != std::hash<int>{}(10) ||
      h(moved_again) != std::hash<int>{}(27))
    return 5;

  return *sc + *sd;
}
