/* cf-test
purpose = "Verify object identity and read both subobjects during constant evaluation."
clauses = ["expr.static.cast", "expr.const"]
mode = "run"
result = 42
*/
struct B {
  int n = 3;
};
struct P {
  int pad = 1;
};
struct D : P, B {
  int x = 39;
  constexpr D() = default;
  D(const B &) = delete;
};
template<class T> constexpr const T &read(const B &b) {
  return static_cast<const T &>(b);
}
struct Iter {
  B &b;
  constexpr const D &operator*() const { return static_cast<const D &>(b); }
};
constexpr int f() {
  D d;
  B &b = d;
  auto &&r = static_cast<const D &>(b);
  return (&r == &d) ? r.n + r.x : 0;
}
static_assert(f() == 42);
int main() { return f(); }
