/* cf-test
purpose = "A local variable splice is an assignable lvalue"
clauses = ["expr.reflect", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int x = 40;
  constexpr auto r = ^^x;
  [:r:] += 2;
  return x;
}
