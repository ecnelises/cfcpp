/* cf-test
purpose = "Require all non-variant scalar subobjects to have an initial value."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.init.const"
*/
struct X {
  int n = 42, y;
};
template<class T> constexpr T x; // cf-fail
int main() { return x<X>.n; }
