/* cf-test
purpose = "Check the dependent type of a static member variable template."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  ~X() {}
};
struct Holder {
  template<class T> static constexpr T x{}; // cf-fail
};
int main() { return Holder::x<X>.n; }
