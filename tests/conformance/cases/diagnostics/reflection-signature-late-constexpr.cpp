/* cf-test
purpose = "An ordinary constexpr function returning its enclosing class cannot escalate."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
using I = decltype(^^::);
struct X {
  static constexpr X f() { return X{}; } // cf-fail
  I v;
};
int main() { return sizeof(X) ? 42 : 1; }
