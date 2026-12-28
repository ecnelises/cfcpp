/* cf-test
purpose = "Follow a pointer to a class containing a function pointer with a reflection result."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
struct A;
struct E {
  A *a;
};
void f(const E &); // cf-fail
using I = decltype(^^::);
struct A {
  int n;
  using F = I (*)(int);
  F f;
};
int main() { return 42; }
