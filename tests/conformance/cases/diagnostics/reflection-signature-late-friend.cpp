/* cf-test
purpose = "Check a friend function that takes its incomplete host by value."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
using I = decltype(^^::);
struct X {
  friend void f(X) {} // cf-fail
  I v;
};
int main() { return sizeof(X) ? 42 : 1; }
