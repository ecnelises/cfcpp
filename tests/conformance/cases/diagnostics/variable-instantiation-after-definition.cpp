/* cf-test
purpose = "Reject an explicit specialization following an explicit instantiation definition."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> T v = 42;
template int v<int>;
template<> int v<int> = 42; // cf-fail
int main() { return 42; }
