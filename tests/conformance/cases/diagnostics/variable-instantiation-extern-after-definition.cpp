/* cf-test
purpose = "Reject an extern instantiation declaration following the definition."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
template int v<int>;
extern template int v<int>; // cf-fail
int main() { return 42; }
