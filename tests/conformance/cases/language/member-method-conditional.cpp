/* cf-test
purpose = "The conditional operator forms a common member pointer type across base classes and exception specifications."
clauses = ["conv.mem", "conv.fctptr", "expr.cond", "expr.type"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B {
  int n;
  int f() const noexcept { return n; }
};
struct C : A, B {
  int g() const { return x; }
};
int read(C &c, bool b) {
  auto p = b ? &B::f : &C::g;
  return (c.*p)();
}
int main() {
  C c{{2}, {40}};
  return read(c, true) + read(c, false);
}
