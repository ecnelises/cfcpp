/* cf-test
purpose = "Roll back header, bitmap and element allocations on insertion failure."
clauses = ["hive.modifiers", "hive.capacity"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
#include <memory>
struct Budget {
  int room;
  int live = 0;
};
template <class T> struct A {
  using value_type = T;
  Budget *b;
  explicit A(Budget *p) noexcept : b(p) {}
  template <class U> A(const A<U> &a) noexcept : b(a.b) {}
  T *allocate(std::size_t n) {
    if (!b->room)
      throw std::bad_alloc{};
    --b->room;
    auto p = std::allocator<T>().allocate(n);
    ++b->live;
    return p;
  }
  void deallocate(T *p, std::size_t n) noexcept {
    --b->live;
    std::allocator<T>().deallocate(p, n);
  }
  template <class U> bool operator==(const A<U> &a) const noexcept {
    return b == a.b;
  }
};
int main() {
  Budget budget{0};
  {
    std::hive<int, A<int>> h(std::hive_limits(65, 65), A<int>(&budget));
    for (int fail = 0; fail < 3; ++fail) {
      budget.room = fail;
      try {
        h.emplace(1);
        return 1;
      } catch (const std::bad_alloc &) {
      }
      if (budget.live || h.capacity() || !h.empty())
        return 2;
    }
    budget.room = 3;
    h.reserve(65);
    auto e = h.emplace(42);
    if (*e != 42 || budget.room != 0)
      return 3;
    auto capacity = h.capacity();
    try {
      h.reserve(66);
      return 4;
    } catch (const std::bad_alloc &) {
    }
    if (*e != 42 || h.capacity() != capacity)
      return 5;
  }
  return budget.live == 0 ? 42 : 6;
}
