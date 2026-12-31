/* cf-test
purpose = "Reject an extra empty head on a namespace variable partial."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> constexpr int a = 0;
template<> template<class U> constexpr int a<U *> = 42; // cf-fail
int main() { return 42; }
