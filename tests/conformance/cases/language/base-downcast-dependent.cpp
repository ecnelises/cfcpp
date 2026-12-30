/* cf-test
purpose = "Substitute the cast target in a function template."
clauses = ["expr.static.cast", "temp.inst"]
mode = "run"
result = 42
*/
int calls;
struct Pad {
  int n = 7;
};
struct B {
  int value = 40;
};
struct D : Pad, B {
  int bonus = 2;
  D() = default;
  D(const B &) {
    calls++;
    bonus = 8;
  }
};
template<class T> const T &down(const B &b) {
  return static_cast<const T &>(b);
}
int main() {
  D d;
  B &b = d;
  const D &r = down<D>(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
