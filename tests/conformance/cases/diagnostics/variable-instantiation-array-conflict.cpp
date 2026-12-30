/* cf-test
purpose = "Reject a conflicting known array bound."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v[2] = {21, 21};
template int v<int>[3]; // cf-fail
int main() { return 42; }
