/* cf-test
purpose = "Use record members as constant array bounds"
clauses = ["stmt.expand", "expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  int a, b;
};
int main() {
  int n = 0;
  template for (constexpr auto x : S{20, 22}) { n += sizeof(char[x]); }
  return n;
}
