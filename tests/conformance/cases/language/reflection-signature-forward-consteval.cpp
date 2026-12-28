/* cf-test
purpose = "An explicitly immediate declaration remains valid when a later definition makes its result consteval-only."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
struct A;
consteval A f(int);
using I = decltype(^^::);
struct B;
struct A {
  int n;
  B *b;
};
struct B {
  A *a;
  I v;
};
int main() { return 42; }
