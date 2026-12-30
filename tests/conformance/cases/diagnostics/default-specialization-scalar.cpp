/* cf-test
purpose = "Reject a substituted int with no initializer."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.init.const"
*/
struct X;
template<class T> constexpr T x; // cf-fail
auto p = &x<int>;
int main() { return 42; }
