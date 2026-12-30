/* cf-test
purpose = "Require an initializer for a pointer to data member."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.init.const"
*/
struct X;
template<class T> constexpr T x; // cf-fail
auto p = &x<int X::*>;
int main() { return 42; }
