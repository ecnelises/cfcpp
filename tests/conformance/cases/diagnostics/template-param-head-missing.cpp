/* cf-test
purpose = "Keep the defaults of the argument template out of the parameter scope."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class = char> constexpr int n = 42;
template <template <class> auto V> int f() { return V<>; } // cf-fail
int main() { return f<n>(); }
