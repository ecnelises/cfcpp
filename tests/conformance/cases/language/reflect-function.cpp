/* cf-test
purpose = "Call a spliced free function"
clauses = ["expr.reflect", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
int f(int a) { return a + 1; }
constexpr auto r = ^^f;
int main() { return [:r:](41); }
