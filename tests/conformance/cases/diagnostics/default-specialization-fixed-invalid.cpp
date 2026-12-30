/* cf-test
purpose = "Reject uninitialized integer storage at use."
clauses = ["temp.decls"]
mode = "diagnose"
code = "E.init.const"
*/
template<class T> constexpr int x; // cf-fail
int main() { return x<int>; }
