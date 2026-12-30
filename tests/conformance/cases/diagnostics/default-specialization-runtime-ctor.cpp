/* cf-test
purpose = "Reject a default constructor that is not constexpr."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  X() {}
};
template<class T> constexpr T x; // cf-fail
int main() { return x<X>.n; }
