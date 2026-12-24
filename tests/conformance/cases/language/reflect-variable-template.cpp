/* cf-test
purpose = "Splice a template argument in a variable template"
clauses = ["expr.reflect", "temp.param", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
constexpr int n = 42;
template <auto r> constexpr auto val = [:r:];
int main() { return val<^^n>; }
