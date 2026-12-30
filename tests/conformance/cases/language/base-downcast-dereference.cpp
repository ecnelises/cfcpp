/* cf-test
purpose = "Return the adjusted reference through an iterator-like dereference operator."
clauses = ["expr.static.cast", "over.oper"]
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
struct R {
  B &x;
  const D &operator*() const { return static_cast<const D &>(x); }
};
int main() {
  D d;
  B &b = d;
  const D &r = *R{b};
  return &r == &d && calls == 0 ? 42 : 1;
}
