/* cf-test
purpose = "Splicing a constexpr variable recovers its value"
clauses = ["expr.reflect", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
constexpr int v = 42;
constexpr auto r = ^^v;
static_assert([:r:] == 42);
int main() { return [:r:]; }
