/* cf-test
purpose = "A variable instantiation must name a template-id."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
template int v; // cf-fail
int main() { return 42; }
