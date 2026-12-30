/* cf-test
purpose = "A second primary cannot introduce more template parameters."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern int v;
template<class T, class U> int v = 42; // cf-fail
int main() { return 42; }
