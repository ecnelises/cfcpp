/* cf-test
purpose = "Reject a second definition using the underlying scalar type."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
using I = int;
template<class T> I f(T) { return 1; }
template<class T> int f(T) { return 2; } // cf-fail
int main() { return 42; }
