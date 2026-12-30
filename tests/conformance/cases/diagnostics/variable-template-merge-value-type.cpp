/* cf-test
purpose = "A constant parameter cannot change from long to int."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<long T> extern int v;
template<int T> int v = 42; // cf-fail
int main() { return 42; }
