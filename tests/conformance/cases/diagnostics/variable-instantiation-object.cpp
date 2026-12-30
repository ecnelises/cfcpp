/* cf-test
purpose = "An ordinary object cannot be explicitly instantiated."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
int v = 42;
template int v<int>; // cf-fail
int main() { return 42; }
