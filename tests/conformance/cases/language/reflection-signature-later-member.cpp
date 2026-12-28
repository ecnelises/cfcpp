/* cf-test
purpose = "The implicit object parameter alone does not make a member signature consteval-only."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
using I = decltype(^^::);
struct X {
  int f() { return 1; }
  I v;
};
int main() { return sizeof(X) ? 42 : 1; }
