/* cf-test
purpose = "Require the type template parameter constraint even for an unconstrained argument."
clauses = ["temp.arg.template", "temp.names"]
mode = "diagnose"
code = "E.template"
years = [20, 23, 26]
*/
template <class T>
concept Wide = sizeof(T) > 1;
template <class> struct X {
  int n = 42;
};
template <class> constexpr int v = 42;
template <template <Wide> class T> int f() {
  T<char> x; // cf-fail
  return x.n;
}
int main() { return f<X>(); }
