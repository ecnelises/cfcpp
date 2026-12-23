/* cf-test
purpose = "Resolve an alias when naming a scalar conversion."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
using Num = int;
struct X {
  operator Num() const { return 42; }
};
int main() {
  X x;
  return x.operator Num();
}
