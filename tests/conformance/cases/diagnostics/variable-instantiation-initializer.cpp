/* cf-test
purpose = "Reject an initializer in a variable instantiation."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
template int v<int> = 1; // cf-fail
int main() { return 42; }
