/* cf-test
purpose = "Reject a specialization of function type."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.template"
*/
struct X;
template<class T> constexpr T x;
auto p = &x<int()>; // cf-fail
int main() { return 42; }
