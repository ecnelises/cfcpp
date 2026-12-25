/* cf-test
purpose = "An alias template cannot omit a non-defaulted parameter after a default."
clauses = ["temp.param", "temp.alias"]
mode = "diagnose"
code = "E.template.parameter"
*/
template<class T = int, class U> using X = U; // cf-fail
int main() { return 42; }
