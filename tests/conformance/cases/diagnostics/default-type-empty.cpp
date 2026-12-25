/* cf-test
purpose = "A template parameter needs an argument after its equals sign."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template.parameter"
*/
template<class T = > struct X {}; // cf-fail
int main() { return 42; }
