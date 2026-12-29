/* cf-test
purpose = "Require consistent constexpr specifiers after alias expansion."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
using I = int;
template<class T> constexpr I f(T);
template<class T> int f(T) { return 2; } // cf-fail
int main() { return 42; }
