/* cf-test
purpose = "Reject an implicit constructor that calls a runtime function."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
int fn() { return 42; }
struct X {
  int n = fn(); // cf-fail
};
template<class T> constexpr T x;
int main() { return x<X>.n; }
