/* cf-test
purpose = "Follow a member pointer through two mutually recursive classes."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
struct A;
void f(int A::*); // cf-fail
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
