/* cf-test
purpose = "Grant private assignment access at its point of use."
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
class Holder {
  B data;
  Holder &operator=(const Holder &) = default;

public:
  void set(int x) { data.value.n = x; }
  int copy(const Holder &a) {
    *this = a;
    return data.value.n;
  }
};
int main() {
  Holder a, b;
  a.set(39);
  return b.copy(a);
}
