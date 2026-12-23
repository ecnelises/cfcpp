/* cf-test
purpose = "Release the allocated table and every constructed element on a failed range construction."
clauses = ["deque.cons","except.ctor"]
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
    Item items[] = {Item(7), Item(17), Item(23)};
    try {
      std::deque<Item, Arena<Item>> d(items, items + 3, Arena<Item>(p));
      return 1;
    } catch (int code) {
      if (code != 10 || alive != 3)
        return 2;
    }
  }
  return alive == 0 && !p.outstanding ? 42 : 3;
}
