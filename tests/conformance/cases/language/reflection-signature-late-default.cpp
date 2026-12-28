/* cf-test
purpose = "Check a defaulted copy declaration preceding a reflected field."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
using I = decltype(^^::);
struct X {
  X(const X &) = default;
  I v;
};
int main() { return sizeof(X) ? 42 : 1; }
