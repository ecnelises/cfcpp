/* cf-test
purpose = "Reject storage for an incomplete class specialization."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
struct X;
template<class T> constexpr T x; // cf-fail
auto p = &x<X>;
int main() { return 42; }
