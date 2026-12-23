/* cf-test
purpose = "Move a dependent base element from a derived source."
clauses = ["temp.inst","class.copy.ctor"]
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
struct D : B {
  D() = default;
  D(D &&d) : B(static_cast<D &&>(d)) {}
};
int main() {
  D a;
  a.value.n = 40;
  D d(static_cast<D &&>(a));
  return d.value.n;
}
