/* cf-test
purpose = "Provide explicit arguments to a spliced function template"
clauses = ["expr.reflect", "basic.splice"]
mode = "run"
result = 42
years = [26]
*/
template <class T> constexpr int foo(T n) { return n; }
constexpr auto r = ^^foo;
int main() { return template[:r:]<int>(42); }
