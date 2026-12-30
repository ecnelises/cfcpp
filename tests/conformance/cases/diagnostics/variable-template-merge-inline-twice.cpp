/* cf-test
purpose = "An inline definition cannot be repeated in the same translation unit."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> inline int v = 1;
template<class T> inline int v = 42; // cf-fail
int main() { return 42; }
