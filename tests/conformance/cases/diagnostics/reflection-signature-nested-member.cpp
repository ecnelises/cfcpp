/* cf-test
purpose = "A field of pointer-to-member type can make an earlier reference parameter consteval-only."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
struct A;
void f(A &); // cf-fail
using I = decltype(^^::);
struct A {
  int n;
  I A::*p;
};
int main() { return 42; }
