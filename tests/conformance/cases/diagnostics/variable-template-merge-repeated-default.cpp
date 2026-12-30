/* cf-test
purpose = "Reject repeated default arguments on the same variable template parameter."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T = int> extern T v;
template<class U = int> U v = 42; // cf-fail
int main() { return v<>; }
