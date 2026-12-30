/* cf-test
purpose = "A type parameter and a constant parameter cannot declare the same variable template."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern int v;
template<int N> int v = 42; // cf-fail
int main() { return 42; }
