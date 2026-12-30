/* cf-test
purpose = "Reject a defaulted class that leaves an int member uninitialized."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.init.const"
*/
struct X {
  int n;
};
template<class T> constexpr T x; // cf-fail
int main() { return x<X>.n; }
