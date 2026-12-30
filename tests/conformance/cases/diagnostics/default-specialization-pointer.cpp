/* cf-test
purpose = "Reject default initialization of a pointer specialization."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.init.const"
*/
struct X;
template<class T> constexpr T x; // cf-fail
auto p = &x<int *>;
int main() { return 42; }
