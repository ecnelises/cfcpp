/* cf-test
purpose = "An immediate function selects a type"
clauses = ["expr.reflect", "dcl.type.splice"]
mode = "run"
result = 42
years = [26]
*/
using I = decltype(^^::);
consteval I f(bool b) { return b ? ^^int : ^^bool; }
static_assert(f(true) == ^^int);
int main() {
  typename[:f(true):] i = 42;
  return i;
}
