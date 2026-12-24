/* cf-test
purpose = "Expand an initializer list of type reflections"
clauses = ["expr.reflect", "stmt.expand", "dcl.type.splice"]
mode = "run"
result = 42
years = [26]
*/
consteval int f() {
  int n = 0;
  template for (constexpr auto r : {^^int, ^^short}) {
    n += sizeof(typename[:r:]);
  }
  return n * 7;
}
int main() { return f(); }
