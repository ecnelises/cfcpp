/* cf-test
purpose = "Support C++26 std::polymorphic with virtual dispatch, deep copy preserving dynamic type, in_place_type and initializer_list construction, valueless-after-move, constexpr evaluation, stateful allocators, and std::pmr::polymorphic."
clauses = ["polymorphic", "polymorphic.ctor", "polymorphic.assign", "polymorphic.obs", "polymorphic.swap"]
mode = "run"
result = 42
years = [26]
hosted = true
reference_requires = {__cpp_lib_polymorphic = 202502}
*/
#include <initializer_list>
#include <memory>
#include <memory_resource>
#include <type_traits>
#include <utility>
#include <version>

static_assert(__cpp_lib_polymorphic >= 202502L);

struct Base {
  constexpr virtual ~Base() = default;
  constexpr virtual int eval() const = 0;
  constexpr virtual void bump(int delta) = 0;
};

struct AddNode : Base {
  int v;
  constexpr explicit AddNode(int x = 0) : v(x) {}
  constexpr AddNode(std::initializer_list<int> il, int extra) : v(extra) {
    for (int x : il)
      v += x;
  }
  constexpr int eval() const override { return v; }
  constexpr void bump(int delta) override { v += delta; }
};

struct DoubleNode : Base {
  int v;
  constexpr explicit DoubleNode(int x = 0) : v(x) {}
  constexpr int eval() const override { return v * 2; }
  constexpr void bump(int delta) override { v += delta; }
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
  std::polymorphic<Base> a(std::in_place_type<AddNode>, {1, 2, 3}, 4);
  std::polymorphic<Base> b = a;
  b->bump(10);
  if (a->eval() != 10 || b->eval() != 20)
    return 1;
  std::polymorphic<Base> c(DoubleNode(6));
  std::polymorphic<Base> d = c;
  d->bump(1);
  if (c->eval() != 12 || d->eval() != 14)
    return 2;
  std::polymorphic<Base> e(std::move(a));
  if (!a.valueless_after_move() || e->eval() != 10)
    return 3;
  a = c;
  if (a.valueless_after_move() || a->eval() != 12)
    return 4;
  swap(a, d);
  return a->eval() + d->eval();
}

static_assert(test_constexpr() == 26);

int main() {
  StatefulAlloc<Base> alloc1(1), alloc2(2);
  std::polymorphic<Base, StatefulAlloc<Base>> sa(
      std::allocator_arg, alloc1, std::in_place_type<AddNode>, 10);
  std::polymorphic<Base, StatefulAlloc<Base>> sb(
      std::allocator_arg, alloc2, std::in_place_type<DoubleNode>, 6);
  sb = sa;
  if (sb.get_allocator().id != 1 || sb->eval() != 10)
    return 1;

  std::polymorphic<Base, StatefulAlloc<Base>> sc(std::allocator_arg, alloc2,
                                                 std::move(sa));
  if (sc.get_allocator().id != 2 || sc->eval() != 10)
    return 2;

  std::polymorphic<Base, StatefulAlloc<Base>> sd(std::allocator_arg, alloc1,
                                                 DoubleNode(16));
  swap(sc, sd);
  if (sc.get_allocator().id != 1 || sc->eval() != 32 ||
      sd.get_allocator().id != 2 || sd->eval() != 10)
    return 3;

  std::pmr::polymorphic<Base> pmr_val(std::allocator_arg,
                                      std::pmr::get_default_resource(),
                                      std::in_place_type<DoubleNode>, 21);
  if (pmr_val->eval() != 42)
    return 4;

  return sc->eval() + sd->eval();
}
