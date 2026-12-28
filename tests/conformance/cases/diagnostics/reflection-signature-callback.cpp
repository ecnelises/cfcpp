/* cf-test
purpose = "A pointer to a callback returning an incomplete class follows the final member graph."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
struct A;
void f(A (*)()); // cf-fail
using I = decltype(^^::);
struct A {
  int n;
  I *v;
};
int main() { return 42; }
