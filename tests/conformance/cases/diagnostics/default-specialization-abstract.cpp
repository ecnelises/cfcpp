/* cf-test
purpose = "Reject direct initialization of an abstract class."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.class.abstract"
*/
struct X {
  int n = 42;
  virtual void f() = 0;
};
template<class T> constexpr T x; // cf-fail
int main() { return x<X>.n; }
