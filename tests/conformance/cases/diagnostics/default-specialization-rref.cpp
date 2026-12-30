/* cf-test
purpose = "Require an initializer for a rvalue reference."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
struct X;
template<class T> constexpr T x; // cf-fail
auto p = &x<int &&>;
int main() { return 42; }
