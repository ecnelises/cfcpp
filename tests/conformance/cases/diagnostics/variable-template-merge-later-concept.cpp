/* cf-test
purpose = "A concept cannot take an existing variable template name."
clauses = ["temp.decls", "temp.concept"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int v = 42;
template<class T> // cf-fail
concept v = true;
int main() { return 42; }
