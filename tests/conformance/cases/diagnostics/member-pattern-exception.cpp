/* cf-test
purpose = "Preserve exception specification checks after alias expansion."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.except.spec"
*/
using I = int;
template<class T> int f(I, T) noexcept;
template<class T> int f(int, T) { return 2; } // cf-fail
int main() { return 42; }
