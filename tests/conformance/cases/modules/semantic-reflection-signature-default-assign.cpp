/* cf-test
purpose = "An imported defaulted assignment can replace a reflected field in a constant expression."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_default_assign.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_default_assign;
using I = decltype(^^::);
consteval bool check() {
  X<I> a(^^int);
  X<I> b(^^long);
  b = a;
  return b.v == ^^int;
}
static_assert(check());
int main() {
  X<int> a(42);
  return a.v;
}
