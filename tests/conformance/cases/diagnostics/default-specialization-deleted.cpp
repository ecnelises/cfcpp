/* cf-test
purpose = "Diagnose a deleted default constructor at the point of use."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct X {
  X() = delete;
  int n = 42;
};
template<class T> constexpr T x; // cf-fail
int main() { return x<X>.n; }
