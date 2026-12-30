/* cf-test
purpose = "Reject an explicit specialization following an extern instantiation."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> T v = 42;
extern template int v<int>;
template<> int v<int> = 42; // cf-fail
int main() { return 42; }
