/* cf-test
purpose = "A throwing endpoint construction must preserve element addresses, iterators and size."
clauses = ["deque.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
#include <memory>
struct Pool {
  int outstanding = 0;
  int left = -1;
};
template <class T> struct Arena {
  using value_type = T;
  Pool *p;
  explicit Arena(Pool &s) noexcept : p(&s) {}
  template <class U> Arena(const Arena<U> &a) noexcept : p(a.p) {}
  T *allocate(std::size_t n) {
    if (p->left == 0)
      throw std::bad_alloc{};
    if (p->left > 0)
      --p->left;
    T *result = std::allocator<T>{}.allocate(n);
    ++p->outstanding;
    return result;
  }
  void deallocate(T *addr, std::size_t n) noexcept {
    --p->outstanding;
    std::allocator<T>{}.deallocate(addr, n);
  }
  template <class U> bool operator==(const Arena<U> &a) const noexcept {
    return p == a.p;
  }
};
int alive = 0;
struct Item {
  int n;
  explicit Item(int v) : n(v) {
    if (v < 0)
      throw 9;
    ++alive;
  }
  Item(const Item &other) : n(other.n) {
    if (n == 17)
      throw 10;
    ++alive;
  }
  Item(Item &&other) noexcept : n(other.n) { ++alive; }
  Item &operator=(Item &&) = default;
  ~Item() { --alive; }
};
int main() {
  Pool p;
  {
    std::deque<Item, Arena<Item>> d{Arena<Item>(p)};
    d.emplace_back(42);
    auto it = d.begin();
    auto ref = &d.front();
    try {
      d.emplace_front(-1);
      return 1;
    } catch (int n) {
      if (n != 9)
        return 2;
    }
    if (d.size() != 1 || it != d.begin() || &d[0] != ref || it->n != 42 ||
        alive != 1)
      return 3;
    try {
      d.emplace_back(-1);
      return 4;
    } catch (int) {
    }
    if (d.size() != 1 || it != d.begin() || alive != 1)
      return 5;
  }
  return alive == 0 && p.outstanding == 0 ? 42 : 6;
}
