/* cf-test
purpose = "Use a protected defaulted assignment from a derived member."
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
struct Parent {
  Leaf<int> leaf;

protected:
  Parent &operator=(const Parent &) = default;
};
struct Sub : Parent {
  void set(const Sub &s) { Parent::operator=(s); }
};
int main() {
  Sub x, y;
  x.leaf.n = 39;
  y.set(x);
  return y.leaf.n;
}
