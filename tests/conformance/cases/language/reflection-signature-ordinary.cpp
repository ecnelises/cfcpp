/* cf-test
purpose = "A self-referential class with ordinary fields can be a runtime parameter."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
struct A;
void f(A *);
using I = decltype(^^::);
struct A {
  A *n;
  int x;
};
int main() { return 42; }
