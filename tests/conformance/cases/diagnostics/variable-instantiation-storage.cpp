/* cf-test
purpose = "Disallow extern as a decl-specifier after the template keyword."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
template extern int v<int>; // cf-fail
int main() { return 42; }
