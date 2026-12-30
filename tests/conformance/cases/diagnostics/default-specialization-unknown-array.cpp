/* cf-test
purpose = "Diagnose the missing bound and incomplete element at the point of use."
clauses = ["dcl.init"]
mode = "diagnose"
code = "E.sema"
*/
struct X;
template<class T> constexpr T x; // cf-fail
auto p = &x<X[]>;
int main() { return 42; }
