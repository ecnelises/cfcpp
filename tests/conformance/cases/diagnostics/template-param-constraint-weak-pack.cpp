/* cf-test
purpose = "Check each application of a constrained parameter pack."
clauses = ["temp.arg.template", "temp.names"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class T>
concept Wide = sizeof(T) > 1;
template <class> struct X {
  int n = 42;
};
template <class> constexpr int v = 42;
template <template <Wide> auto... V> int f() { return (V<char> + ...); } // cf-fail
int main() { return f<v, v>(); }
