/* cf-test
purpose = "An explicit static definition cannot follow a declaration with external linkage."
clauses = ["temp.inst", "basic.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern int v;
template<class T> static int v = 42; // cf-fail
int main() { return v<int>; }
