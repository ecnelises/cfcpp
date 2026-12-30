/* cf-test
purpose = "Reject a specialization of void type."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
struct X;
template<class T> constexpr T x; // cf-fail
auto p = &x<void>;
int main() { return 42; }
