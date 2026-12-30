/* cf-test
purpose = "Reject an array of uninitialized scalar elements."
clauses = ["dcl.init"]
mode = "diagnose"
code = "E.init.const"
*/
struct X;
template<class T> constexpr T x; // cf-fail
auto p = &x<int[3]>;
int main() { return 42; }
