/* cf-test
purpose = "Retain an unused dependent assignment body in sizeof."
clauses = ["temp.inst","class.copy.assign"]
mode = "run"
result = 42
*/
template <class T> struct Leaf {
  int n = 0;
  constexpr Leaf() = default;
  constexpr Leaf(const Leaf &x) : n(x.n + 1) {}
  constexpr Leaf(Leaf &&x) : n(x.n + 2) {}
  constexpr Leaf &operator=(const Leaf &x) {
    n = x.n + 3;
    return *this;
  }
  constexpr Leaf &operator=(Leaf &&x) {
    n = x.n + 4;
    return *this;
  }
};
struct B {
  Leaf<int> value;
  constexpr B() = default;
  constexpr B(const B &) = default;
  constexpr B(B &&) = default;
  constexpr B &operator=(const B &) = default;
  constexpr B &operator=(B &&) = default;
};
template <class T> struct Guard {
  Guard &operator=(const Guard &) {
    static_assert(sizeof(T) == 0);
    return *this;
  }
};
struct Box {
  Guard<int> value;
  Box &operator=(const Box &) = default;
};
int main() {
  Box x, y;
  return sizeof(x = y) ? 42 : 0;
}
