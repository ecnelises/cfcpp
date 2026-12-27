/* cf-test
purpose = "A static cast back to the secondary base preserves the original member and the null value."
clauses = ["conv.mem", "expr.static.cast", "expr.eq", "expr.mptr.oper"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B {
  int y;
  int get() const { return y; }
};
struct C : A, B {};
using Base = int (B::*)() const;
using Member = int (C::*)() const;
Base restore(Member m) { return static_cast<Base>(m); }
int main() {
  B b{42};
  Member p = &B::get;
  if (restore(nullptr) || restore(p) != &B::get)
    return 1;
  return (b.*restore(p))();
}
