/* cf-test
purpose = "Diagnose repeated defaults after alias expansion."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
using I = int;
template<class T> int f(I, T = 1);
template<class T> int f(int, T = 2) { return 2; } // cf-fail
int main() { return 42; }
