/* cf-test
purpose = "A variable template cannot take an existing concept name."
clauses = ["temp.decls", "temp.concept"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T>
concept v = true;
template<class T> int v = 42; // cf-fail
int main() { return 42; }
