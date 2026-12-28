/* cf-test
purpose = "A later array of reflections makes the previously declared return type consteval-only."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
struct A;
A f(int); // cf-fail
using I = decltype(^^::);
struct A {
  int n;
  I v[2];
};
int main() { return 42; }
