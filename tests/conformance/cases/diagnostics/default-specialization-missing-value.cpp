/* cf-test
purpose = "Reject a constexpr constructor leaving a value indeterminate."
clauses = ["dcl.constexpr", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n;
  constexpr X() {}
};
template<class T> constexpr T x; // cf-fail
int main() { return x<X>.n; }
