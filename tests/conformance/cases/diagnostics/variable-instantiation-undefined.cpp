/* cf-test
purpose = "Require a template definition somewhere in the unit providing the instantiation."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> extern T v;
template int v<int>; // cf-fail
int main() { return 42; }
