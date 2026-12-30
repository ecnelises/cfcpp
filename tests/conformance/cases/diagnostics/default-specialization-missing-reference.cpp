/* cf-test
purpose = "Reject a class with an unbound reference member."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.init.const"
*/
struct X {
  int &n;
};
template<class T> constexpr T x; // cf-fail
int main() { return x<X>.n; }
