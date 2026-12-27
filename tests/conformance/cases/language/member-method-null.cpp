/* cf-test
purpose = "An adjusted null member pointer compares equal to a directly initialized null pointer of the derived class."
clauses = ["conv.mem", "expr.eq", "conv.bool"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B { int y; };
struct C : A, B {};
using P = void (B::*)();
using Q = void (C::*)();
bool test(P p, Q q) {
  Q converted = p;
  return !converted && converted == q && !(q != converted);
}
int main() { return test(nullptr, Q{}) ? 42 : 1; }
