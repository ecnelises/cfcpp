/* cf-test
purpose = "Reflect a type after substituting a template argument"
clauses = ["expr.reflect", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T> constexpr bool f() { return ^^T == ^^int; }
static_assert(f<int>() && !f<double>());
int main() { return 42; }
