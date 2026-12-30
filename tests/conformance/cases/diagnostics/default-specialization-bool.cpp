/* cf-test
purpose = "Reject an uninitialized bool specialization during instantiation."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.init.const"
*/
struct X;
template<class T> constexpr T x; // cf-fail
auto p = &x<bool>;
int main() { return 42; }
