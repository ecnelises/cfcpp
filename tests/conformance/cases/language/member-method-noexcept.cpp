/* cf-test
purpose = "A nonthrowing function pointer can lose noexcept while the object is adjusted to a base."
clauses = ["conv.mem", "conv.fctptr", "expr.mptr.oper"]
mode = "run"
result = 42
*/
struct A { int n; };
struct B {
  int x;
  int add(int n) const noexcept { return x + n; }
};
struct C : A, B {};
using Pointer = int (C::*)(int) const;
Pointer convert(decltype(&B::add) p) { return p; }
int main() {
  C c{{1}, {40}};
  return (c.*convert(&B::add))(2);
}
