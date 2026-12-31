/* cf-test
purpose = "Reject an extra empty head on a function template."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<> template<class T> void f(T) {} // cf-fail
int main() { return 42; }
