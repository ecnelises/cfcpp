/* cf-test
purpose = "Check the type after default initialization of a variable template."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  ~X() {}
};
template<class T> constexpr T x; // cf-fail
int main() { return x<X>.n; }
