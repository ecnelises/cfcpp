/* cf-test
purpose = "Preserve endpoints on allocation failure in push_back and bulk insertion."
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
struct Cell {
  int value;
  int padding[15]{};
  Cell(int x) : value(x) {}
};
int verify_insert(int budget, bool front) {
  Pool p;
  {
    std::deque<Cell, Arena<Cell>> d(18, 7, Arena<Cell>(p));
    d.front() = 17;
    d.back() = 25;
    auto b = d.begin();
    auto e = d.end();
    Cell *addr = &d[6];
    p.left = budget;
    try {
      d.insert(front ? b : e, 40, 3);
      if (d.size() != 58 || (front ? d.begin() : d.end() - 1)->value != 3)
        return 4;
    } catch (const std::bad_alloc &) {
      if (d.size() != 18 || b != d.begin() || e != d.end() || &d[6] != addr ||
          addr->value != 7 || b->value + (e - 1)->value != 42)
        return 5;
      p.left = -1;
      d.push_front(8);
      d.resize(36, 9);
      if (d[1].value != 17 || d[18].value != 25 || d.back().value != 9)
        return 6;
    }
  }
  return p.outstanding == 0 ? 0 : 7;
}
int main() {
  if (int err = verify_insert(13, false))
    return err;
  if (int err = verify_insert(14, true))
    return err;
  Pool p;
  {
    std::deque<int, Arena<int>> d{Arena<int>(p)};
    d.push_back(42);
    p.left = 0;
    while (d.size() < 4096) {
      auto b = d.begin();
      auto e = d.end();
      auto n = d.size();
      try {
        d.push_back(9);
      } catch (const std::bad_alloc &) {
        if (n != d.size() || b != d.begin() || e != d.end() || *b != 42)
          return 1;
        break;
      }
    }
    p.left = -1;
    d.push_front(0);
    if (d[1] != 42)
      return 2;
  }
  return p.outstanding == 0 ? 42 : 3;
}
