/* cf-test
purpose = "Check arity against the parameter even for a variadic argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class...> constexpr int n = 42;
template <template <class> auto V> int f() { return V<int, int>; } // cf-fail
int main() { return f<n>(); }
